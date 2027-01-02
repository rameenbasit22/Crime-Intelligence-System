#!/bin/bash
SERVER=${SERVER:-$PWD/build/server}
PORT=8095
URL="http://localhost:$PORT"
WORK=$(mktemp -d)
FAILED=0
PID=""

start_server() {
    (cd "$WORK"; setsid nohup "$SERVER" $PORT > "$WORK/server.log" 2>&1 < /dev/null & echo $! > "$WORK/pid")
    PID=$(cat "$WORK/pid")
    for i in $(seq 1 50); do
        if [ "$(curl -s -m 2 -o /dev/null -w '%{http_code}' $URL/me)" = "401" ]; then
            return
        fi
        sleep 0.1
    done
}

stop_server() {
    kill $PID 2>/dev/null
    for i in $(seq 1 50); do
        if [ "$(curl -s -m 1 -o /dev/null -w '%{http_code}' $URL/me)" = "000" ]; then
            return
        fi
        sleep 0.1
    done
}

trap 'stop_server; rm -rf "$WORK"' EXIT

check() {
    if [ "$2" = "$3" ]; then
        echo "ok   $1"
    else
        echo "FAIL $1 (expected $3, got $2)"
        FAILED=1
    fi
}

contains() {
    if echo "$2" | grep -q "$3"; then
        echo "ok   $1"
    else
        echo "FAIL $1 (missing $3 in $2)"
        FAILED=1
    fi
}

code() {
    curl -s -m 10 -o /dev/null -w "%{http_code}" "$@"
}

body() {
    curl -s -m 10 "$@"
}

login_token() {
    curl -s -m 10 -X POST -d "username=$1&password=$2" $URL/login | sed 's/.*"token":"\([^"]*\)".*/\1/'
}

ids() {
    echo "$1" | grep -o '"id":[0-9]*' | cut -d: -f2 | paste -sd, -
}

case_fields() {
    echo "crime_type=$1&location=Lahore&date=$2&description=Test-case&severity=$3&priority=$4"
}

as() {
    echo "Authorization: Bearer $1"
}

start_server

check "signup admin" "$(code -X POST -d 'username=admin&password=adminpass' $URL/signup)" 201
check "signup rameen" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 201
check "signup sara" "$(code -X POST -d 'username=sara&password=secret34' $URL/signup)" 201
ADMIN=$(login_token admin adminpass)
RAMEEN=$(login_token rameen secret12)
SARA=$(login_token sara secret34)
check "raise the action limit" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_actions=1000' $URL/admin/config)" 200

check "list without token" "$(code $URL/cases)" 401
check "add without token" "$(code -X POST -d "$(case_fields Theft 2026-03-10 8 4)" $URL/cases)" 401
check "missing field" "$(code -X POST -H "$(as $RAMEEN)" -d 'crime_type=Theft' $URL/cases)" 400
check "bad date" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Theft 10-03-2026 8 4)" $URL/cases)" 400
check "severity too high" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Theft 2026-03-10 11 4)" $URL/cases)" 400
check "severity not a number" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Theft 2026-03-10 abc 4)" $URL/cases)" 400
check "line break in text" "$(code -X POST -H "$(as $RAMEEN)" -d "crime_type=Theft&location=Lahore&date=2026-03-10&description=two%0Alines&severity=5&priority=5" $URL/cases)" 400

check "add case 1" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Theft 2026-03-10 8 4)" $URL/cases)" 201
check "add case 2" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Fraud 2026-01-05 3 9)" $URL/cases)" 201
check "add case 3" "$(code -X POST -H "$(as $SARA)" -d "$(case_fields Assault 2026-02-20 9 2)" $URL/cases)" 201
check "add case 4" "$(code -X POST -H "$(as $SARA)" -d "$(case_fields Robbery 2026-03-01 8 4)" $URL/cases)" 201

contains "case 1 details" "$(body -H "$(as $SARA)" $URL/cases/1)" '"crime_type":"Theft".*"owner":"rameen"'
check "unknown case" "$(code -H "$(as $SARA)" $URL/cases/99)" 404
check "get without token" "$(code $URL/cases/1)" 401

check "list by id" "$(ids "$(body -H "$(as $SARA)" $URL/cases)")" "1,2,3,4"
check "sort by severity" "$(ids "$(body -H "$(as $SARA)" "$URL/cases?sort=severity")")" "2,1,4,3"
check "sort by priority" "$(ids "$(body -H "$(as $SARA)" "$URL/cases?sort=priority")")" "3,1,4,2"
check "sort by date" "$(ids "$(body -H "$(as $SARA)" "$URL/cases?sort=date")")" "2,3,4,1"
check "bad sort" "$(code -H "$(as $SARA)" "$URL/cases?sort=colour")" 400
check "list limit" "$(ids "$(body -H "$(as $SARA)" "$URL/cases?limit=2")")" "1,2"

check "urgent cases" "$(ids "$(body -H "$(as $SARA)" $URL/cases/urgent)")" "3,1,4"
check "urgent limit" "$(ids "$(body -H "$(as $SARA)" "$URL/cases/urgent?limit=1")")" "3"
check "raise threshold" "$(code -X PUT -H "$(as $ADMIN)" -d 'priority_threshold=9' $URL/admin/config)" 200
check "urgent after raising threshold" "$(ids "$(body -H "$(as $SARA)" $URL/cases/urgent)")" "3"
check "lower threshold" "$(code -X PUT -H "$(as $ADMIN)" -d 'priority_threshold=7' $URL/admin/config)" 200

check "update someone else's case" "$(code -X PUT -H "$(as $SARA)" -d "$(case_fields Burglary 2026-03-11 6 6)" $URL/cases/1)" 403
check "update own case" "$(code -X PUT -H "$(as $RAMEEN)" -d "$(case_fields Burglary 2026-03-11 6 6)" $URL/cases/1)" 200
contains "update is visible" "$(body -H "$(as $SARA)" $URL/cases/1)" '"crime_type":"Burglary".*"severity":6'
check "admin updates any case" "$(code -X PUT -H "$(as $ADMIN)" -d "$(case_fields Murder 2026-02-21 10 10)" $URL/cases/3)" 200
check "update unknown case" "$(code -X PUT -H "$(as $RAMEEN)" -d "$(case_fields Burglary 2026-03-11 6 6)" $URL/cases/99)" 404
check "update with bad input" "$(code -X PUT -H "$(as $RAMEEN)" -d "$(case_fields Burglary 2026-03-11 0 6)" $URL/cases/1)" 400

check "delete someone else's case" "$(code -X DELETE -H "$(as $SARA)" $URL/cases/2)" 403
check "delete own case" "$(code -X DELETE -H "$(as $RAMEEN)" $URL/cases/2)" 200
check "deleted case is gone" "$(code -H "$(as $SARA)" $URL/cases/2)" 404
check "deleted case not listed" "$(ids "$(body -H "$(as $SARA)" $URL/cases)")" "1,3,4"
check "delete twice" "$(code -X DELETE -H "$(as $RAMEEN)" $URL/cases/2)" 404

contains "sara cannot undo rameen's change" "$(body -X POST -H "$(as $SARA)" $URL/cases/undo)" 'made by rameen'
check "sara undo status" "$(code -X POST -H "$(as $SARA)" $URL/cases/undo)" 403
contains "delete cannot be undone" "$(body -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 'cannot be undone'
check "rameen cannot undo admin's change" "$(code -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 403
check "admin undoes own update" "$(code -X POST -H "$(as $ADMIN)" $URL/cases/undo)" 200
contains "case 3 is restored" "$(body -H "$(as $SARA)" $URL/cases/3)" '"crime_type":"Assault".*"severity":9'
check "rameen undoes her update" "$(code -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 200
contains "case 1 is restored" "$(body -H "$(as $SARA)" $URL/cases/1)" '"crime_type":"Theft".*"severity":8'
check "sara undoes her add" "$(code -X POST -H "$(as $SARA)" $URL/cases/undo)" 200
check "undone add is gone" "$(code -H "$(as $SARA)" $URL/cases/4)" 404
check "admin undoes someone else's add" "$(code -X POST -H "$(as $ADMIN)" $URL/cases/undo)" 200
check "that case is gone too" "$(code -H "$(as $SARA)" $URL/cases/3)" 404
contains "cannot undo add of a deleted case" "$(body -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 'deleted later'
check "rameen undoes her first add" "$(code -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 200
check "all cases gone" "$(ids "$(body -H "$(as $SARA)" $URL/cases)")" ""
check "nothing left to undo" "$(code -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 404

check "add case A" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-01 8 5)" $URL/cases)" 201
check "limit cases to one" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_cases=1' $URL/admin/config)" 200
check "over the case limit" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-02 2 2)" $URL/cases)" 403
contains "case limit message" "$(body -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-02 2 2)" $URL/cases)" 'limit is 1'
check "other user not blocked by case limit" "$(code -X POST -H "$(as $SARA)" -d "$(case_fields Arson 2026-04-02 2 2)" $URL/cases)" 201
check "restore case limit" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_cases=100' $URL/admin/config)" 200
check "limit urgent cases to one" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_active=1' $URL/admin/config)" 200
check "over the urgent limit" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-03 9 9)" $URL/cases)" 403
contains "urgent limit message" "$(body -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-03 9 9)" $URL/cases)" 'urgent cases'
check "non urgent case is fine" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-03 3 3)" $URL/cases)" 201
check "cannot raise to urgent at the limit" "$(code -X PUT -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-03 9 3)" $URL/cases/7)" 403
check "restore urgent limit" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_active=15' $URL/admin/config)" 200

check "set a tiny action limit" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_actions=1' $URL/admin/config)" 200
check "over the action limit" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-04 3 3)" $URL/cases)" 429
contains "action limit message" "$(body -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-04 3 3)" $URL/cases)" 'resets in'
check "reading is not limited" "$(code -H "$(as $RAMEEN)" $URL/cases)" 200
check "signup newbie" "$(code -X POST -d 'username=newbie&password=secret56' $URL/signup)" 201
NEWBIE=$(login_token newbie secret56)
check "new account first action" "$(code -X POST -H "$(as $NEWBIE)" -d "$(case_fields Arson 2026-04-04 3 3)" $URL/cases)" 201
check "new account second action" "$(code -X POST -H "$(as $NEWBIE)" -d "$(case_fields Arson 2026-04-05 3 3)" $URL/cases)" 429
check "raise the action limit again" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_actions=1000' $URL/admin/config)" 200

check "lock the app" "$(code -X PUT -H "$(as $ADMIN)" -d 'locked=1' $URL/admin/config)" 200
check "add while locked" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-06 3 3)" $URL/cases)" 423
check "update while locked" "$(code -X PUT -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-04-06 3 3)" $URL/cases/5)" 423
check "delete while locked" "$(code -X DELETE -H "$(as $RAMEEN)" $URL/cases/5)" 423
check "undo while locked" "$(code -X POST -H "$(as $RAMEEN)" $URL/cases/undo)" 423
check "read while locked" "$(code -H "$(as $RAMEEN)" $URL/cases)" 200
check "unlock the app" "$(code -X PUT -H "$(as $ADMIN)" -d 'locked=0' $URL/admin/config)" 200

BEFORE=$(ids "$(body -H "$(as $SARA)" $URL/cases)")
check "history has case adds" "$(body -H "$(as $ADMIN)" "$URL/investigations/history?limit=500" | grep -o '"action":"add"' | wc -l | tr -d ' ')" 8
contains "history has deletes" "$(body -H "$(as $ADMIN)" "$URL/investigations/history?limit=500")" '"action":"delete"'
contains "history has undos" "$(body -H "$(as $ADMIN)" "$URL/investigations/history?limit=500")" '"action":"undo"'

stop_server
check "server really stopped" "$(code $URL/me)" 000
check "cases.bin magic" "$(head -c 4 "$WORK/cases.bin")" CRIM
check "index.bin magic" "$(head -c 4 "$WORK/index.bin")" INDX
start_server
ADMIN=$(login_token admin adminpass)
RAMEEN=$(login_token rameen secret12)
SARA=$(login_token sara secret34)
check "undo stack starts empty after restart" "$(code -X POST -H "$(as $ADMIN)" $URL/cases/undo)" 404
check "cases survive restart" "$(ids "$(body -H "$(as $SARA)" $URL/cases)")" "$BEFORE"
contains "owner survives restart" "$(body -H "$(as $SARA)" $URL/cases/5)" '"owner":"rameen"'
check "limit cases to one again" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_cases=1' $URL/admin/config)" 200
check "owner counts survive restart" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-05-01 3 3)" $URL/cases)" 403
check "restore case limit again" "$(code -X PUT -H "$(as $ADMIN)" -d 'max_cases=100' $URL/admin/config)" 200
check "add after restart" "$(code -X POST -H "$(as $RAMEEN)" -d "$(case_fields Arson 2026-05-01 3 3)" $URL/cases)" 201
contains "ids continue after restart" "$(ids "$(body -H "$(as $SARA)" $URL/cases)")" ',9$'

if [ $FAILED -eq 0 ]; then
    echo "server cases test passed"
fi
exit $FAILED