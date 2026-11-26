#pragma once

#if defined(_MSC_VER) && __has_cpp_attribute(msvc::no_unique_address)
#    define ALLOY_NO_UNIQUE_ADDRESS [[msvc::no_unique_address]]
#elif __has_cpp_attribute(no_unique_address)
#    define ALLOY_NO_UNIQUE_ADDRESS [[no_unique_address]]
#else
#    define ALLOY_NO_UNIQUE_ADDRESS
#endif

namespace alloy::core {

} // namespace alloy::core
