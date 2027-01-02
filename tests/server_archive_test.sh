#!/bin/bash
SERVER=${SERVER:-/tmp/server}
PORT=8094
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

code() {
    curl -s -m 10 -o /dev/null -w "%{http_code}" "$@"
}

contains() {
    if echo "$2" | grep -q "$3"; then
        echo "ok   $1"
    else
        echo "FAIL $1 (missing $3)"
        FAILED=1
    fi
}

login_token() {
    curl -s -m 10 -X POST -d "username=$1&password=$2" $URL/login | sed 's/.*"token":"\([^"]*\)".*/\1/'
}

archive_list() {
    curl -s -m 10 -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives
}

start_server

check "signup admin" "$(code -X POST -d 'username=admin&password=adminpass' $URL/signup)" 201
check "signup rameen" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 201
ADMIN=$(login_token admin adminpass)
RAMEEN=$(login_token rameen secret12)

check "archive without token" "$(code -X POST $URL/investigations/archive)" 401
check "archive as investigator" "$(code -X POST -H "Authorization: Bearer $RAMEEN" $URL/investigations/archive)" 403
check "list without token" "$(code $URL/investigations/archives)" 401
contains "no archives yet" "$(archive_list)" '"archives":\[\]'

for i in $(seq 1 30); do
    curl -s -m 10 -o /dev/null -X PUT -H "Authorization: Bearer $ADMIN" -d "max_actions=$((i + 10))" $URL/admin/config
done

check "create archive" "$(code -X POST -H "Authorization: Bearer $ADMIN" $URL/investigations/archive)" 201
contains "list has archive 1" "$(archive_list)" '"id":1,'
contains "created by admin" "$(archive_list)" '"created_by":"admin"'

curl -s -m 10 -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/1 > "$WORK/report1.txt"
ORIGINAL=$(archive_list | sed 's/.*"original_size":\([0-9]*\).*/\1/')
STORED=$(archive_list | sed 's/.*"stored_size":\([0-9]*\).*/\1/')
check "report size matches original_size" "$(wc -c < "$WORK/report1.txt" | tr -d ' ')" "$ORIGINAL"
check "report is smaller when stored" "$([ "$STORED" -lt "$ORIGINAL" ] && echo yes)" yes
contains "report shows first signup" "$(cat "$WORK/report1.txt")" 'Account created: admin'
contains "report shows second signup" "$(cat "$WORK/report1.txt")" 'Account created: rameen'
contains "report shows settings change" "$(cat "$WORK/report1.txt")" 'Changed settings: max_actions'
contains "report has entry count" "$(cat "$WORK/report1.txt")" '^Entries: 32$'

check "unknown archive" "$(code -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/99)" 404
check "archive zero" "$(code -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/0)" 404
check "archive not a number" "$(code -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/abc)" 404
check "read archive without token" "$(code $URL/investigations/archives/1)" 401

contains "archive is in the history" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" "$URL/investigations/history?limit=1")" '"action":"archive"'
contains "history names the archive" "$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" "$URL/investigations/history?limit=1")" 'Archived history report 1'

check "second archive" "$(code -X POST -H "Authorization: Bearer $ADMIN" $URL/investigations/archive)" 201
contains "second report includes the first archive" "$(curl -s -m 10 -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/2)" 'Archived history report 1'

SIZES=$(archive_list | grep -o '"stored_size":[0-9]*' | cut -d: -f2 | awk '{s += $1} END {print s}')
check "archive.bin size" "$(stat -c %s "$WORK/archive.bin")" "$((12 + SIZES))"

check "lock the app" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'locked=1' $URL/admin/config)" 200
check "archive while locked" "$(code -X POST -H "Authorization: Bearer $ADMIN" $URL/investigations/archive)" 423
check "read while locked" "$(code -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/1)" 200
check "unlock the app" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'locked=0' $URL/admin/config)" 200

stop_server
check "server really stopped" "$(code $URL/me)" 000
start_server
ADMIN=$(login_token admin adminpass)
RAMEEN=$(login_token rameen secret12)
contains "archives survive restart" "$(archive_list)" '"id":2,'
curl -s -m 10 -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/1 > "$WORK/report1_again.txt"
check "report identical after restart" "$(cmp "$WORK/report1.txt" "$WORK/report1_again.txt" && echo same)" same
check "archive after restart" "$(code -X POST -H "Authorization: Bearer $ADMIN" $URL/investigations/archive)" 201
contains "ids continue after restart" "$(archive_list)" '"id":3,'
contains "third report readable" "$(curl -s -m 10 -H "Authorization: Bearer $RAMEEN" $URL/investigations/archives/3)" 'Archived history report 2'

if [ $FAILED -eq 0 ]; then
    echo "server archive test passed"
fi
exit $FAILED