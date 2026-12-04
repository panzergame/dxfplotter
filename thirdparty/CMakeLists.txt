add_subdirectory(cavaliercontours)
add_subdirectory(cereal)
add_subdirectory(fmt)
add_subdirectory(libdxfrw)
add_subdirectory(nanoflann)
add_subdirectory(yaml-cpp)

# Redefine fmt to avoid add_module_library from their source
add_library(fmt INTERFACE)
target_include_directories(fmt SYSTEM INTERFACE fmt/include)
target_compile_definitions(fmt INTERFACE FMT_HEADER_ONLY)
add_library(fmt::fmt ALIAS fmt)
