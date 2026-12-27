#include <bits/stdc++.h>
#include <z3++.h>
using namespace std;
using namespace z3;

/*
Z3 USAGE

g++ {filepath}.cpp \
    -I"$HOME/projects/libz3/src/api/c++" \
    -I"$HOME/projects/libz3/src/api" \
    -L"$HOME/projects/libz3/build" \
    -lz3 \
    -o {filepath}

{filepath}
*/

int main() {
    config cfg;
    cfg.set("auto_config", true);
    context c(cfg);
    solver s(c);

    expr x = c.real_const("x");
    expr y = c.real_const("y");
    expr p = c.real_const("p");
    s.add(x == p*p*(1 - y*y) + 2*p*(1 - p)*(1 - y));
    s.add(y == 1 - p*p*x*x);
    s.add(1 == (-2 * p*p*x) * (-2 * p*p*y - 2 * p + 2 * p*p));

    cout << s.check() << "\n";
    model m = s.get_model();
    set_param("pp.decimal", false);
    cout << m << "\n";

    return 0;
}