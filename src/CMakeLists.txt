cmake_minimum_required(VERSION 3.17)

set(CMAKE_INCLUDE_CURRENT_DIR ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

if(WIN32)
    set(QT_SELECT qt5.15)
    find_package(PkgConfig REQUIRED)
	list(APPEND CMAKE_PROGRAM_PATH "${INSTALL_PATH}/tools/qt5/bin")
endif()

set(CMAKE_FIND_ROOT_PATH ${INSTALL_PATH}/lib/cmake/)

find_package(PkgConfig REQUIRED)

if(WIN32)
	set(CMAKE_PREFIX_PATH "${INSTALL_PATH}")
endif()

if(WIN32)
    pkg_check_modules(mpfr REQUIRED IMPORTED_TARGET mpfr)
    find_package(Boost REQUIRED COMPONENTS property_tree iostreams filesystem)
    find_package(BZip2 REQUIRED)
    find_package(RapidJSON CONFIG REQUIRED)
    find_package(unofficial-libharu CONFIG REQUIRED)
endif()

if(NOT REMOTE_SOLVER)
    find_package(yutovo-calculator REQUIRED)
    find_package(yutovo-solver REQUIRED)
endif()

find_package(yutovo-editor REQUIRED PATHS ${INSTALL_PATH}/lib/cmake/)
find_package(yutovo-logger REQUIRED PATHS ${INSTALL_PATH}/lib/cmake/)
find_package(MathGL2 REQUIRED PATHS ${INSTALL_PATH}/lib/cmake)

find_package(Qt5 COMPONENTS Widgets REQUIRED)
find_package(Qt5 COMPONENTS Network REQUIRED)
find_package(Qt5 COMPONENTS PrintSupport REQUIRED)

if(WIN32)
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /utf-8 /bigobj /EHsc /MP")
else()
    pkg_check_modules(mpfr REQUIRED IMPORTED_TARGET mpfr)
    pkg_check_modules(gmp REQUIRED IMPORTED_TARGET gmp)
endif()

if (Qt5Widgets_FOUND)
    if (Qt5Widgets_VERSION VERSION_LESS 5.14.0)
        message(FATAL_ERROR "Minimum supported Qt5 version is 5.14")
    endif()
else()
    message(SEND_ERROR "The Qt5Widgets library could not be found!")
endif(Qt5Widgets_FOUND)

add_executable(${PROJECT_NAME} WIN32 
    main.cpp
    document_widget.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    about.ui
    resources.qrc
    qt_window.cpp
    qt_pdf_window.cpp
    document_window.cpp
    command_map.cpp
    about_dialog.cpp
    settings_dialog.ui
    settings_dialog.cpp
    system_settings_form.ui
    system_settings_form.cpp
    interface_settings_form.ui
    interface_settings_form.cpp
    result_settings_form.ui
    result_settings_form.cpp
    set_uint_dialog.ui
    set_uint_dialog.cpp
    matrix_dialog.cpp
    find_dialog.ui
    find_dialog.cpp
    set_unit_dialog.ui
    set_unit_dialog.cpp
    colors_settings_form.ui
    colors_settings_form.cpp
    documents_settings_form.ui
    documents_settings_form.cpp
    fonts_settings_form.ui
    fonts_settings_form.cpp
    computation_settings_form.ui
    computation_settings_form.cpp
    properties_dialog.ui
    properties_dialog.cpp
    link_dialog.ui
    link_dialog.cpp
    terms_of_use_dialog.ui
    terms_of_use_dialog.cpp
    privacy_policy_dialog.ui
    privacy_policy_dialog.cpp
    graph_settings_dialog.cpp
    plot_format_dialog.cpp
    export_pdf_dialog.ui
    export_pdf_dialog.cpp
    prompt_form.cpp
    whats_new_dialog.ui
    whats_new_dialog.cpp
    whats_new_dialog.h
    feedback_dialog.h
    feedback_dialog.cpp
    feedback_dialog.ui
    update_available_dialog.h
    update_available_dialog.cpp
    update_available_dialog.ui
)

if (NOT WIN32)
    if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        if (CMAKE_BUILD_TYPE STREQUAL "Debug" OR CMAKE_BUILD_TYPE STREQUAL "RelWithDebInfo")
            add_compile_options(-Og -g -fsanitize=undefined -fsanitize=address -fno-omit-frame-pointer)
            add_definitions(-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_EXTENSIVE)
            add_definitions(-D_LIBCPP_ENABLE_ASSERTIONS)
            target_link_options(${PROJECT_NAME} PRIVATE -fsanitize=undefined -fsanitize=address)
        endif()
    endif()
endif()

if(WIN32)
    set(APP_ICON_RESOURCE "${CMAKE_CURRENT_SOURCE_DIR}/images/mainicon.ico")
    set(APP_RC_FILE "${CMAKE_CURRENT_BINARY_DIR}/icon.rc")
    file(WRITE "${APP_RC_FILE}" "1 ICON \"${APP_ICON_RESOURCE}\"\n")
    target_sources(${PROJECT_NAME} PRIVATE "${APP_RC_FILE}")
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES DEBUG_POSTFIX ${CMAKE_DEBUG_POSTFIX})

if(BUILD_TESTS)
    target_compile_definitions(${PROJECT_NAME} PRIVATE BUILD_TESTS)
endif()

if(NOT WIN32)
    target_compile_options(${PROJECT_NAME} PRIVATE -fPIC -static-libstdc++)
endif()

target_include_directories(${PROJECT_NAME} PRIVATE
    ${INSTALL_PATH}/include
)

if(REMOTE_SOLVER)
    target_link_libraries(${PROJECT_NAME} PUBLIC
        yutovo-editor
        yutovo-logger
        Qt5::Widgets
        z
        mgl
    )
elseif(NOT WIN32)
    target_link_libraries(${PROJECT_NAME} PUBLIC
        libstdc++.a
        yutovo-editor
        yutovo-logger
        yutovo-calculator
        yutovo-solver
        Qt5::Widgets
        Qt5::Network
        Qt5::PrintSupport
        z
        fontconfig
    )
else()
    target_link_libraries(${PROJECT_NAME} PUBLIC
        yutovo-editor
        yutovo-logger
        yutovo-calculator
        yutovo-solver
        Qt5::Widgets
        Qt5::Network
		Qt5::PrintSupport
        mgl
        Boost::property_tree
		BZip2::BZip2
        unofficial::libharu::hpdf
    )
endif()

set(TS_FILES
    translations/yutovo-editor_ru.ts
    translations/yutovo-desktop_ru.ts
    translations/yutovo-editor_en.ts
    translations/yutovo-desktop_en.ts
    translations/yutovo-editor_es.ts
    translations/yutovo-desktop_es.ts
    translations/yutovo-editor_pt_BR.ts
    translations/yutovo-desktop_pt_BR.ts
    translations/yutovo-editor_de.ts
    translations/yutovo-desktop_de.ts
    translations/yutovo-editor_fr.ts
    translations/yutovo-desktop_fr.ts
    translations/yutovo-editor_it.ts
    translations/yutovo-desktop_it.ts
    translations/yutovo-editor_nl.ts
    translations/yutovo-desktop_nl.ts
)

find_program(LRELEASE_EXECUTABLE NAMES lrelease lrelease-qt5 lrelease-qt6)

if(NOT LRELEASE_EXECUTABLE)
    message(FATAL_ERROR "lrelease not found.")
endif()

set(QM_FILES)

foreach(TS_FILE ${TS_FILES})
    get_filename_component(TS_NAME ${TS_FILE} NAME_WE)
    set(QM_FILE ${CMAKE_CURRENT_BINARY_DIR}/${TS_NAME}.qm)
    list(APPEND QM_FILES ${QM_FILE})

    add_custom_command(
        OUTPUT ${QM_FILE}
        COMMAND ${LRELEASE_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/${TS_FILE} -qm ${QM_FILE}
        DEPENDS ${TS_FILE}
        COMMENT "Generating ${QM_FILE}"
        VERBATIM
    )
endforeach()

add_custom_target(translate ALL
    DEPENDS ${QM_FILES}
)

set(QM_FILES ${QM_FILES} PARENT_SCOPE)

if(NOT WIN32)
    install(
        TARGETS ${PROJECT_NAME}
        EXPORT ${PROJECT_NAME}
        DESTINATION ${INSTALL_PATH}/bin
        COMPONENT ${PROJECT_NAME}
    )
    install(FILES ${QM_FILES}
        DESTINATION ${INSTALL_PATH}/bin
        COMPONENT ${PROJECT_NAME})
endif()

if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${INSTALL_PATH}/plugins/platforms"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/platforms"
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${INSTALL_PATH}/bin"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/../setup/Windows/fonts"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/fonts"
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${QM_FILES}
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
    )
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${INSTALL_PATH}/bin/$<IF:$<CONFIG:Debug>,yutovo-solver-calculator-workerd.exe,yutovo-solver-calculator-worker.exe>"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/yutovo-solver-calculator-worker.exe"
    )
else()
    # Keep the calculator worker binary next to the application executable
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        set(CALCULATOR_WORKER_NAME yutovo-solver-calculator-workerd)
    else()
        set(CALCULATOR_WORKER_NAME yutovo-solver-calculator-worker)
    endif()
    set(CALCULATOR_WORKER_FILE "${INSTALL_PATH}/bin/${CALCULATOR_WORKER_NAME}")
    if(EXISTS "${CALCULATOR_WORKER_FILE}")
        add_custom_command(
            OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/${CALCULATOR_WORKER_NAME}"
            COMMAND ${CMAKE_COMMAND} -E copy "${CALCULATOR_WORKER_FILE}" "${CMAKE_CURRENT_BINARY_DIR}/${CALCULATOR_WORKER_NAME}"
            DEPENDS "${CALCULATOR_WORKER_FILE}"
            COMMENT "Updating the calculator worker binary"
            VERBATIM
        )
        add_custom_target(update_calculator_worker ALL
            DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/${CALCULATOR_WORKER_NAME}"
        )
        add_dependencies(${PROJECT_NAME} update_calculator_worker)
    endif()
endif()
