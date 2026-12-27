#include "auth_service.h"
#include <cstdio>
#include <iostream>
using namespace std;

int main()
{
    int failed = 0;
    const char *file = "auth_test_users.bin";
    remove(file);

    {
        AuthService auth(file);
        if (!auth.load() || auth.user_count() != 0)
        {
            cout << "load without file failed" << endl;
            failed++;
        }

        AuthResult first = auth.signup("admin", "adminpass");
        AuthResult second = auth.signup("rameen", "secret12");
        if (!first.ok || first.role != ROLE_ADMIN || !second.ok || second.role != ROLE_INVESTIGATOR)
        {
            cout << "signup roles failed" << endl;
            failed++;
        }

        if (auth.signup("rameen", "other123").ok || auth.signup("rameen", "other123").status != 409)
        {
            cout << "duplicate username failed" << endl;
            failed++;
        }

        if (auth.signup("ab", "secret12").ok || auth.signup("bad name", "secret12").ok || auth.signup("okname", "123").ok)
        {
            cout << "input checks failed" << endl;
            failed++;
        }

        if (auth.login("rameen", "wrongpass").ok || auth.login("nobody", "secret12").ok)
        {
            cout << "wrong login failed" << endl;
            failed++;
        }

        AuthResult in = auth.login("rameen", "secret12");
        User user;
        if (!in.ok || in.token.size() != 32 || !auth.check_token(in.token, user) || string(user.username) != "rameen")
        {
            cout << "login and token failed" << endl;
            failed++;
        }

        if (auth.check_token("faketoken", user))
        {
            cout << "fake token accepted failed" << endl;
            failed++;
        }

        if (!auth.logout(in.token) || auth.check_token(in.token, user) || auth.logout(in.token))
        {
            cout << "logout failed" << endl;
            failed++;
        }
    }

    {
        AuthService again(file);
        if (!again.load() || again.user_count() != 2)
        {
            cout << "reload after restart failed" << endl;
            failed++;
        }
        AuthResult in = again.login("admin", "adminpass");
        if (!in.ok || in.role != ROLE_ADMIN)
        {
            cout << "login after restart failed" << endl;
            failed++;
        }
        if (again.signup("admin", "adminpass").ok)
        {
            cout << "duplicate after restart failed" << endl;
            failed++;
        }
    }

    remove(file);
    if (failed == 0)
    {
        cout << "all auth service tests passed" << endl;
    }
    return failed;
}
