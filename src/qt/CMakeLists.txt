add_module_library(qt_module qt.cpp)
target_link_libraries(qt_module PUBLIC Qt6::Core Qt6::Gui)
