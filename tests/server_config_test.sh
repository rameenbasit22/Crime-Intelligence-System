#!/bin/bash
SERVER=${SERVER:-/tmp/server}
PORT=8091
URL="http://localhost:$PORT"
WORK=$(mktemp -d)
FAILED=0
PID=""

start_server() {
    (cd "$WORK"; ENABLE_TEST_ROUTES=1 setsid nohup "$SERVER" $PORT > "$WORK/server.log" 2>&1 < /dev/null & echo $! > "$WORK/pid")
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

code() {
    curl -s -m 10 -o /dev/null -w "%{http_code}" "$@"
}

contains() {
    if echo "$2" | grep -q "$3"; then
        echo "ok   $1"
    else
        echo "FAIL $1 (missing $3 in $2)"
        FAILED=1
    fi
}

login_token() {
    curl -s -m 10 -X POST -d "username=$1&password=$2" $URL/login | sed 's/.*"token":"\([^"]*\)".*/\1/'
}

start_server

check "signup admin" "$(code -X POST -d 'username=admin&password=adminpass' $URL/signup)" 201
check "signup rameen" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 201
ADMIN=$(login_token admin adminpass)
RAMEEN=$(login_token rameen secret12)

check "config without token" "$(code $URL/admin/config)" 401
check "config as investigator" "$(code -H "Authorization: Bearer $RAMEEN" $URL/admin/config)" 403
check "config update as investigator" "$(code -X PUT -H "Authorization: Bearer $RAMEEN" -d 'max_actions=99' $URL/admin/config)" 403
check "config as admin" "$(code -H "Authorization: Bearer $ADMIN" $URL/admin/config)" 200
contains "default max_actions" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" $URL/admin/config)" '"max_actions":20'
contains "nine settings" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" $URL/admin/config)" '"locked":0'

check "update max_actions" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=3' $URL/admin/config)" 200
contains "update applied" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" $URL/admin/config)" '"max_actions":3'
check "zero rejected" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=0' $URL/admin/config)" 400
check "unknown setting rejected" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'colour=3' $URL/admin/config)" 400
check "text rejected" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=abc' $URL/admin/config)" 400
check "mixed update rejected" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_cases=50&window_minutes=0' $URL/admin/config)" 400
contains "nothing changed after bad updates" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" $URL/admin/config)" '"max_cases":100'

check "write 1" "$(code -X POST -H "Authorization: Bearer $RAMEEN" $URL/test/write)" 200
check "write 2" "$(code -X POST -H "Authorization: Bearer $RAMEEN" $URL/test/write)" 200
check "write 3" "$(code -X POST -H "Authorization: Bearer $RAMEEN" $URL/test/write)" 200
check "write 4 over the limit" "$(code -X POST -H "Authorization: Bearer $RAMEEN" $URL/test/write)" 429
contains "limit message" "$(curl -s -m 10 -X POST -H "Authorization: Bearer $RAMEEN" $URL/test/write)" 'resets in'
check "other account not limited" "$(code -X POST -H "Authorization: Bearer $ADMIN" $URL/test/write)" 200

check "raise limit live" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=5' $URL/admin/config)" 200
check "write after raising limit" "$(code -X POST -H "Authorization: Bearer $RAMEEN" $URL/test/write)" 200

check "lock the app" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'locked=1' $URL/admin/config)" 200
check "write while locked" "$(code -X POST -H "Authorization: Bearer $ADMIN" $URL/test/write)" 423
check "signup while locked" "$(code -X POST -d 'username=newuser&password=password1' $URL/signup)" 423
check "login while locked" "$(code -X POST -d 'username=rameen&password=secret12' $URL/login)" 200
check "admin can still read config while locked" "$(code -H "Authorization: Bearer $ADMIN" $URL/admin/config)" 200
check "unlock the app" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'locked=0' $URL/admin/config)" 200
check "signup after unlock" "$(code -X POST -d 'username=newuser&password=password1' $URL/signup)" 201

check "save two settings" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'poll_seconds=4&priority_threshold=8' $URL/admin/config)" 200

OLD_ADMIN=$ADMIN
stop_server
check "server really stopped" "$(code $URL/me)" 000
start_server
check "old token invalid after restart" "$(code -H "Authorization: Bearer $OLD_ADMIN" $URL/me)" 401
ADMIN=$(login_token admin adminpass)
contains "max_actions survives restart" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" $URL/admin/config)" '"max_actions":5'
contains "poll_seconds survives restart" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" $URL/admin/config)" '"poll_seconds":4'
check "config.bin size" "$(stat -c %s "$WORK/config.bin")" 48

if [ $FAILED -eq 0 ]; then
    echo "server config test passed"
fi
exit $FAILED