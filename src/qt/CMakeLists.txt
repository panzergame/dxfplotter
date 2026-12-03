add_module_library(qt-core core.cpp)
target_link_libraries(qt-core PUBLIC Qt6::Core Qt6::Gui)

add_module_library(qt-widgets widgets.cpp)
target_link_libraries(qt-widgets PUBLIC qt-core Qt6::Widgets)
