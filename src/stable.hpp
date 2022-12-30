#pragma once

#include <cmath>
#include <iostream>
#include <random>
#include <fstream>
#include <string>
#include <locale>
#include <codecvt>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

#include <locale>
#include <filesystem>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <random>
#include <thread>
#include <vector>
#include <cfloat>
#include <cmath>
#include <chrono>
#include <random>
#include <climits>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <iterator>

#ifdef __GNUC__
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
#include <strstream>
#ifdef __GNUC__
    #pragma GCC diagnostic pop
#endif

#include <stdlib.h>

#ifdef _WIN32
    #include <WinSock2.h>
    #include <sysinfoapi.h>
#else
    #include <sys/time.h>
    #include <unistd.h>
#endif

#include <time.h>
#include <math.h>
#include <limits.h>

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <float.h>

#include <stdint.h>
#include <errno.h>

// vcpkg
#include <libintl.h>

#include <boost/program_options.hpp>
#include <boost/program_options/errors.hpp>
#include <boost/filesystem.hpp>

// submodules
extern "C"
{
#include <random/context.h>
#include <random/rand.h>
#include <random/xor_shift.h>
#include <random/converter.h>
#include <random/buffer_placeholder.h>
}