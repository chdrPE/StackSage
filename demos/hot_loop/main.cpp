#include <cstdio>
#include "../../native/include/stackstage.h"
using namespace std;

SS_FUNC(main) //wraps main() in enter/exit calls

int main() {
    ss::init();
    {
        SS_SCOPE("warmup");
        std::puts("hello");
    }
    SS_MARK("after_hello");
    ss::shutdown();
    return 0;
}