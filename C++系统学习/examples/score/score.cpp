#include "score.h"

#ifdef TRACE_SCORE
#include <iostream>
#endif

namespace grades {
    int normalize(int score) {
        int result = score;
        if (score < 0) result = 0;
        if (score > 100) result = 100;
#ifdef TRACE_SCORE
        std::cout << "raw: " << score << '\n';
#endif
        return result;
    }
}
