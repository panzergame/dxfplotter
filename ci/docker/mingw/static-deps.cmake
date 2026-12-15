# Included after every project() call of the or-tools build: its bundled dependencies are forced
# shared by a plain set() that -D options cannot override, while this runs in their own scope.
set(BUILD_SHARED_LIBS OFF)
set(protobuf_BUILD_SHARED_LIBS OFF)
set(ENABLE_SHARED_LIB OFF)
set(ENABLE_STATIC_LIB ON)

if(PROJECT_NAME STREQUAL "bzip2")
	# The installed ortools config resolves bzip2 with FindBZip2, which only looks for libbz2.a and
	# creates BZip2::BZip2, so the static target must be exported under that name as well.
	cmake_language(DEFER CALL set_target_properties bz2_static PROPERTIES ARCHIVE_OUTPUT_NAME bz2 EXPORT_NAME BZip2)
endif()
