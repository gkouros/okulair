cmake_minimum_required(VERSION 3.22)
project(okulair_qt5_compat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt5 5.15 REQUIRED COMPONENTS Core Gui Widgets Network Test)
find_package(OpenSSL REQUIRED)

add_executable(qt5compat_test
    qt5compat_test.cpp
    ../../part/ai/provider.cpp
    ../../part/ai/provider.h
    ../../part/ai/session.cpp
    ../../part/ai/session.h)
target_link_libraries(qt5compat_test PRIVATE Qt5::Core Qt5::Network Qt5::Test)
enable_testing()
add_test(NAME qt5compat_test COMMAND qt5compat_test)

add_executable(qt5_chatgptauth_test
    ../chatgptauthtest.cpp
    ../../part/ai/chatgptauth.cpp
    ../../part/ai/chatgptauth.h
    ../../part/ai/provider.cpp
    ../../part/ai/provider.h)
target_include_directories(qt5_chatgptauth_test PRIVATE ../..)
target_link_libraries(qt5_chatgptauth_test PRIVATE Qt5::Core Qt5::Gui Qt5::Widgets Qt5::Network Qt5::Test OpenSSL::Crypto)
add_test(NAME qt5_chatgptauth_test COMMAND qt5_chatgptauth_test)
set_tests_properties(qt5_chatgptauth_test PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

set(OKULAIR_QT5_BUILD_DIR "" CACHE PATH "Existing experimental Qt 5 application build (enables the PDF smoke test)")
if(OKULAIR_QT5_BUILD_DIR)
    find_package(Qt5 5.15 REQUIRED COMPONENTS PrintSupport Xml)
    find_package(KF5Config REQUIRED)
    find_package(KF5CoreAddons REQUIRED)
    find_package(KF5Parts REQUIRED)
    find_package(KF5I18n REQUIRED)
    find_package(KF5WidgetsAddons REQUIRED)
    add_executable(qt5_aiassistant_test ../aiassistanttest.cpp
        ../../part/ai/chatgptauth.cpp ../../part/ai/assistantwidget.cpp
        ../../part/ai/workspaces.cpp ../../part/ai/requests.cpp ../../part/ai/readingtools.cpp
        ../../part/ai/session.cpp ../../part/ai/sessionstore.cpp ../../part/ai/provider.cpp)
    target_compile_definitions(qt5_aiassistant_test PRIVATE QT_USE_QSTRINGBUILDER KDESRCDIR="${CMAKE_CURRENT_SOURCE_DIR}/../")
    target_include_directories(qt5_aiassistant_test PRIVATE ../.. "${OKULAIR_QT5_BUILD_DIR}" "${OKULAIR_QT5_BUILD_DIR}/core")
    target_link_libraries(qt5_aiassistant_test PRIVATE "${OKULAIR_QT5_BUILD_DIR}/bin/libOkular6Core.so" Qt5::Widgets Qt5::Network Qt5::Test Qt5::Xml Qt5::PrintSupport KF5::ConfigCore KF5::ConfigGui KF5::CoreAddons KF5::I18n KF5::WidgetsAddons OpenSSL::Crypto)
    add_test(NAME qt5_manual_highlight_test COMMAND qt5_aiassistant_test explainManualHighlight)
    set_tests_properties(qt5_manual_highlight_test PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${OKULAIR_QT5_BUILD_DIR}/bin;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/manual/config;XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/manual/data;XDG_CACHE_HOME=${CMAKE_CURRENT_BINARY_DIR}/manual/cache")
    add_test(NAME qt5_large_document_test COMMAND qt5_aiassistant_test largeDocumentReachesProvider)
    set_tests_properties(qt5_large_document_test PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${OKULAIR_QT5_BUILD_DIR}/bin;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/large-document/config;XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/large-document/data;XDG_CACHE_HOME=${CMAKE_CURRENT_BINARY_DIR}/large-document/cache")
    add_executable(qt5_pdf_smoke pdf_smoke.cpp)
    target_include_directories(qt5_pdf_smoke PRIVATE ../.. "${OKULAIR_QT5_BUILD_DIR}" "${OKULAIR_QT5_BUILD_DIR}/core")
    target_link_libraries(qt5_pdf_smoke PRIVATE "${OKULAIR_QT5_BUILD_DIR}/bin/libOkular6Core.so" Qt5::Widgets Qt5::Xml Qt5::PrintSupport KF5::ConfigCore KF5::ConfigGui KF5::CoreAddons)
    add_test(NAME qt5_pdf_smoke COMMAND qt5_pdf_smoke "${CMAKE_CURRENT_SOURCE_DIR}/../data/simple-multipage.pdf")
    set_tests_properties(qt5_pdf_smoke PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${OKULAIR_QT5_BUILD_DIR}/bin;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/smoke/config;XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/smoke/data;XDG_CACHE_HOME=${CMAKE_CURRENT_BINARY_DIR}/smoke/cache")

    add_executable(qt5_chat_theme_smoke chat_theme_smoke.cpp ../../part/ai/session.cpp ../../part/ai/sessionstore.cpp)
    target_include_directories(qt5_chat_theme_smoke PRIVATE ../.. "${OKULAIR_QT5_BUILD_DIR}" "${OKULAIR_QT5_BUILD_DIR}/core")
    target_link_libraries(qt5_chat_theme_smoke PRIVATE "${OKULAIR_QT5_BUILD_DIR}/bin/libOkular6Core.so" Qt5::Widgets Qt5::Xml Qt5::PrintSupport Qt5::Test KF5::ConfigCore KF5::ConfigGui KF5::CoreAddons KF5::Parts)
    add_test(NAME qt5_chat_theme_smoke COMMAND qt5_chat_theme_smoke "${CMAKE_CURRENT_SOURCE_DIR}/../data/simple-multipage.pdf")
    set_tests_properties(qt5_chat_theme_smoke PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen;QT_PLUGIN_PATH=${OKULAIR_QT5_BUILD_DIR}/bin;XDG_CONFIG_HOME=${CMAKE_CURRENT_BINARY_DIR}/theme/config;XDG_DATA_HOME=${CMAKE_CURRENT_BINARY_DIR}/theme/data;XDG_CACHE_HOME=${CMAKE_CURRENT_BINARY_DIR}/theme/cache")
endif()
