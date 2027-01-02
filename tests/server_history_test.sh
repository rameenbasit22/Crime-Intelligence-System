#!/bin/bash
SERVER=${SERVER:-/tmp/server}
PORT=8092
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
        echo "FAIL $1 (missing $3 in $2)"
        FAILED=1
    fi
}

login_token() {
    curl -s -m 10 -X POST -d "username=$1&password=$2" $URL/login | sed 's/.*"token":"\([^"]*\)".*/\1/'
}

history() {
    curl -s -m 10 -H "Authorization: Bearer $ADMIN" "$URL/investigations/history$1"
}

entry_count() {
    history "$1" | grep -o '"id":' | wc -l | tr -d ' '
}

start_server

check "history without token" "$(code $URL/investigations/history)" 401
check "signup admin" "$(code -X POST -d 'username=admin&password=adminpass' $URL/signup)" 201
check "signup rameen" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 201
ADMIN=$(login_token admin adminpass)

check "history as admin" "$(code -H "Authorization: Bearer $ADMIN" $URL/investigations/history)" 200
check "two signups logged" "$(entry_count)" 2
contains "newest first" "$(history)" '^{"ok":true,"entries":\[{"id":2,'
contains "shows who did it" "$(history)" '"user":"rameen"'
contains "shows action" "$(history)" '"action":"signup"'

check "duplicate signup rejected" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 409
check "failed signup not logged" "$(entry_count)" 2

check "change setting" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=7&poll_seconds=3' $URL/admin/config)" 200
check "config change logged" "$(entry_count)" 3
contains "config entry first" "$(history)" '^{"ok":true,"entries":\[{"id":3,'
contains "config entry has action" "$(history)" '"action":"config"'
contains "config entry names settings" "$(history)" 'Changed settings: max_actions, poll_seconds'
check "bad setting rejected" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=0' $URL/admin/config)" 400
check "bad setting not logged" "$(entry_count)" 3

check "limit 1" "$(entry_count '?limit=1')" 1
check "limit 2" "$(entry_count '?limit=2')" 2
check "limit 0 becomes 1" "$(entry_count '?limit=0')" 1
check "limit above total" "$(entry_count '?limit=100')" 3
check "limit not a number" "$(code -H "Authorization: Bearer $ADMIN" "$URL/investigations/history?limit=abc")" 400
check "history.bin size" "$(stat -c %s "$WORK/history.bin")" 396

stop_server
check "server really stopped" "$(code $URL/me)" 000
start_server
ADMIN=$(login_token admin adminpass)
check "history survives restart" "$(entry_count)" 3
contains "order survives restart" "$(history)" '^{"ok":true,"entries":\[{"id":3,'
check "signup after restart" "$(code -X POST -d 'username=third&password=password3' $URL/signup)" 201
contains "ids continue after restart" "$(history)" '^{"ok":true,"entries":\[{"id":4,'
check "history.bin size after restart" "$(stat -c %s "$WORK/history.bin")" 524

if [ $FAILED -eq 0 ]; then
    echo "server history test passed"
fi
exit $FAILED