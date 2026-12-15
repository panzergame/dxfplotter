# qt_wrap_ui variant for units that import qt.widgets and include the generated header in their
# module purview: the Qt includes uic always emits (even with -n) are stripped, as textual Qt
# there would be attached to the module. --no-qt-namespace drops QT_BEGIN/END_NAMESPACE,
# leaving QT_CONFIG() as the only macro, provided by qt/uicconfig.h.
function (qt_wrap_ui_module outfiles)
    foreach (ui_file ${ARGN})
        get_filename_component(name ${ui_file} NAME_WE)
        get_filename_component(infile ${ui_file} ABSOLUTE)
        set(outfile ${CMAKE_CURRENT_BINARY_DIR}/ui_${name}.h)
        add_custom_command(OUTPUT ${outfile}
            COMMAND Qt6::uic --no-qt-namespace -o ${outfile}.in ${infile}
            COMMAND ${CMAKE_COMMAND} -DIN=${outfile}.in -DOUT=${outfile} -P ${PROJECT_SOURCE_DIR}/cmake/uicstripincludes.cmake
            DEPENDS Qt6::uic ${PROJECT_SOURCE_DIR}/cmake/uicstripincludes.cmake
            MAIN_DEPENDENCY ${infile}
            BYPRODUCTS ${outfile}.in
            VERBATIM)
        set_source_files_properties(${infile} PROPERTIES SKIP_AUTOUIC ON)
        list(APPEND ${outfiles} ${outfile})
    endforeach()
    set(${outfiles} ${${outfiles}} PARENT_SCOPE)
endfunction()
