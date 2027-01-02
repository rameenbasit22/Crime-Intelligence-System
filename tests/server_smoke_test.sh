#!/bin/bash
URL="http://localhost:8080"
FAILED=0

check() {
    if [ "$2" = "$3" ]; then
        echo "ok   $1"
    else
        echo "FAIL $1 (expected $3, got $2)"
        FAILED=1
    fi
}

code() {
    curl -s -o /dev/null -w "%{http_code}" "$@"
}

check "signup first user" "$(code -X POST -d 'username=admin&password=adminpass' $URL/signup)" 201
check "signup second user" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 201
check "duplicate username" "$(code -X POST -d 'username=rameen&password=secret12' $URL/signup)" 409
check "short password" "$(code -X POST -d 'username=newuser&password=123' $URL/signup)" 400
check "wrong password" "$(code -X POST -d 'username=rameen&password=nope1234' $URL/login)" 401
check "no token" "$(code $URL/me)" 401
check "fake token" "$(code -H 'Authorization: Bearer fake' $URL/me)" 401

TOKEN=$(curl -s -X POST -d 'username=rameen&password=secret12' $URL/login | sed 's/.*"token":"\([^"]*\)".*/\1/')
check "login returns token" "${#TOKEN}" 32
check "me with token" "$(code -H "Authorization: Bearer $TOKEN" $URL/me)" 200
check "logout" "$(code -X POST -H "Authorization: Bearer $TOKEN" $URL/logout)" 200
check "me after logout" "$(code -H "Authorization: Bearer $TOKEN" $URL/me)" 401
check "preflight" "$(code -X OPTIONS $URL/login)" 204

if [ $FAILED -eq 0 ]; then
    echo "server smoke test passed"
fi
exit $FAILED