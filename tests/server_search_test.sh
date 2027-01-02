#!/bin/bash
SERVER=${SERVER:-/tmp/server}
PORT=8093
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

search() {
    curl -s -m 10 -H "Authorization: Bearer $ADMIN" "$URL/investigations/history/search$1"
}

found() {
    search "$1" | grep -o '"id":' | wc -l | tr -d ' '
}

start_server

check "signup admin" "$(code -X POST -d 'username=admin&password=adminpass' $URL/signup)" 201
check "signup rameen" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 201
ADMIN=$(login_token admin adminpass)
sleep 2
check "change setting later" "$(code -X PUT -H "Authorization: Bearer $ADMIN" -d 'max_actions=7' $URL/admin/config)" 200

T3=$(curl -s -m 10 -H "Authorization: Bearer $ADMIN" "$URL/investigations/history?limit=1" | sed 's/.*"time":\([0-9]*\).*/\1/')
check "found time of newest entry" "$([ "$T3" -gt 1000000000 ] && echo yes)" yes

check "search without token" "$(code "$URL/investigations/history/search")" 401
check "search everything" "$(found '')" 3
contains "oldest first" "$(search '')" '^{"ok":true,"entries":\[{"id":1,'
check "from newest time" "$(found "?from=$T3")" 1
contains "that one is the config change" "$(search "?from=$T3")" '"action":"config"'
check "to just before newest" "$(found "?to=$((T3 - 1))")" 2
check "exact range" "$(found "?from=$T3&to=$T3")" 1
check "from the start to newest" "$(found "?from=0&to=$T3")" 3
check "range in the future" "$(found "?from=$((T3 + 100))")" 0
contains "empty result is an empty list" "$(search "?from=$((T3 + 100))")" '"entries":\[\]'
check "limit 2" "$(found '?limit=2')" 2
contains "limit keeps the oldest" "$(search '?limit=2')" '^{"ok":true,"entries":\[{"id":1,'
check "from after to" "$(code -H "Authorization: Bearer $ADMIN" "$URL/investigations/history/search?from=10&to=5")" 400
check "from not a number" "$(code -H "Authorization: Bearer $ADMIN" "$URL/investigations/history/search?from=abc")" 400
check "to not a number" "$(code -H "Authorization: Bearer $ADMIN" "$URL/investigations/history/search?to=-5")" 400
check "limit not a number" "$(code -H "Authorization: Bearer $ADMIN" "$URL/investigations/history/search?limit=abc")" 400

stop_server
check "server really stopped" "$(code $URL/me)" 000
start_server
ADMIN=$(login_token admin adminpass)
check "search works after restart" "$(found "?from=$T3")" 1
check "old range after restart" "$(found "?to=$((T3 - 1))")" 2
check "signup after restart" "$(code -X POST -d 'username=third&password=password3' $URL/signup)" 201
check "new entry is found" "$(found "?from=$T3")" 2
contains "new entry comes last" "$(search "?from=$T3")" '"id":4,.*"summary":"Account created: third"'

if [ $FAILED -eq 0 ]; then
    echo "server search test passed"
fi
exit $FAILED