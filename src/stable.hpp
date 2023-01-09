#pragma once

#define _USE_MATH_DEFINES

#include <cmath>
#include <iostream>
#include <fstream>
#include <codecvt>
#include <vector>
#include <random>
#include <iomanip>

#ifdef __GNUC__
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
#include <strstream>
#ifdef __GNUC__
    #pragma GCC diagnostic pop
#endif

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