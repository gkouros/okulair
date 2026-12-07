add_definitions( -DKDESRCDIR="${CMAKE_CURRENT_SOURCE_DIR}/" )

include_directories(${CMAKE_CURRENT_BINARY_DIR}/..)

macro(add_conf_unittest _source)
  set(_test ${_source} ../part/editdrawingtooldialog.cpp)
  get_filename_component(_name ${_source} NAME_WE)
  add_executable( ${_name} ${_test} )
  add_test( NAME ${_name} COMMAND ${_name} )
  ecm_mark_as_test(${_name})
  target_link_libraries( ${_name}
    Qt${OKULAIR_QT_MAJOR}::Test
    Qt${OKULAIR_QT_MAJOR}::Widgets
    Qt${OKULAIR_QT_MAJOR}::Xml
    KF${OKULAIR_QT_MAJOR}::I18n
    KF${OKULAIR_QT_MAJOR}::Completion
    KF${OKULAIR_QT_MAJOR}::WidgetsAddons
  )
endmacro ()

add_conf_unittest(editdrawingtooldialogtest.cpp)

# OkulAIr modification, 2026-11-17: isolated AI protocol, PDF, and UI tests.
if(BUILD_DESKTOP AND OKULAIR_AI)
    ecm_add_test(chatgptauthtest.cpp ../part/ai/chatgptauth.cpp ../part/ai/provider.cpp
        TEST_NAME "chatgptauthtest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Network OpenSSL::Crypto
    )
    ecm_add_test(aisessiontest.cpp ../part/ai/session.cpp ../part/ai/provider.cpp
        TEST_NAME "aisessiontest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Network
    )
    if(Poppler_Qt${OKULAIR_QT_MAJOR}_FOUND)
        ecm_add_test(aisessionstoretest.cpp ../part/ai/session.cpp ../part/ai/sessionstore.cpp
            TEST_NAME "aisessionstoretest"
            LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
        )
        ecm_add_test(aiassistanttest.cpp ../part/ai/chatgptauth.cpp ../part/ai/assistantwidget.cpp ../part/ai/workspaces.cpp ../part/ai/requests.cpp ../part/ai/readingtools.cpp ../part/ai/session.cpp ../part/ai/sessionstore.cpp ../part/ai/provider.cpp
            TEST_NAME "aiassistanttest"
            LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Network okularcore KF${OKULAIR_QT_MAJOR}::ConfigCore KF${OKULAIR_QT_MAJOR}::I18n KF${OKULAIR_QT_MAJOR}::WidgetsAddons OpenSSL::Crypto
        )
    endif()
endif()

ecm_add_test(shelltest.cpp ../shell/shellutils.cpp
    TEST_NAME "shelltest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test okularcore
)

if(Poppler_Qt${OKULAIR_QT_MAJOR}_FOUND)
    if (BUILD_DESKTOP)
        ecm_add_test(parttest.cpp closedialoghelper.cpp
            TEST_NAME "parttest"
            LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore okularpart
        )
        if(OKULAIR_AI)
            target_compile_definitions(parttest PRIVATE OKULAIR_AI_TESTS)
            target_link_libraries(parttest Qt${OKULAIR_QT_MAJOR}::Network)
        endif()
    endif()

    ecm_add_test(visibilitytest.cpp
        TEST_NAME "visibilitytest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
    )

    ecm_add_test(jsfunctionstest.cpp
        TEST_NAME "jsfunctionstest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
    )

    ecm_add_test(formattest.cpp
        TEST_NAME "formattest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
    )

    ecm_add_test(keystroketest.cpp
        TEST_NAME "keystroketest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
    )

    ecm_add_test(signunsignedfieldtest.cpp
        TEST_NAME "signunsignedfieldtest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
    )

    ecm_add_test(richmediatest.cpp
        TEST_NAME "richmediatest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
    )
    if (Poppler_VERSION VERSION_GREATER_EQUAL 26.10.90)
        target_compile_definitions(richmediatest PRIVATE HAVE_RICHMEDIA_INSTANCE_ASSET)
    endif()
endif()

ecm_add_test(suggestedfilenametest.cpp
    TEST_NAME "suggestedfilenametest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test okularcore KF${OKULAIR_QT_MAJOR}::I18n
)

ecm_add_test(documenttest.cpp
    TEST_NAME "documenttest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore KF${OKULAIR_QT_MAJOR}::ThreadWeaver
)

ecm_add_test(searchtest.cpp
    TEST_NAME "searchtest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore
)

ecm_add_test(annotationstest.cpp
    TEST_NAME "annotationstest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore
)

if(BUILD_DESKTOP)
    ecm_add_test(annotationclipboardtest.cpp
        TEST_NAME "annotationclipboardtest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore okularpart
    )
endif()

ecm_add_test(urldetecttest.cpp
    TEST_NAME "urldetecttest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml KF${OKULAIR_QT_MAJOR}::CoreAddons
)

ecm_add_test(editannotationcontentstest.cpp testingutils.cpp
    TEST_NAME "editannotationcontentstest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore
)

ecm_add_test(addremoveannotationtest.cpp testingutils.cpp
    TEST_NAME "addremoveannotationtest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore
)

ecm_add_test(translateannotationtest.cpp testingutils.cpp
    TEST_NAME "translateannotationtest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test Qt${OKULAIR_QT_MAJOR}::Xml okularcore
)

ecm_add_test(modifyannotationpropertiestest.cpp testingutils.cpp
    TEST_NAME "modifyannotationpropertiestest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
)

ecm_add_test(editformstest.cpp
    TEST_NAME "editformstest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
)

ecm_add_test(calculatetexttest.cpp
    TEST_NAME "calculatetexttest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Widgets Qt${OKULAIR_QT_MAJOR}::Test okularcore
)

ecm_add_test(check_distinguished_name_parser.cpp
    TEST_NAME "distinguishednameparser"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test)

if(BUILD_DESKTOP)
    ecm_add_test(mainshelltest.cpp ../shell/okular_main.cpp ../shell/shellutils.cpp ../shell/shell.cpp ../shell/welcomescreen.cpp ../gui/recentitemsmodel.cpp closedialoghelper.cpp
        TEST_NAME "mainshelltest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test okularpart okularcore
    )
    target_compile_definitions(mainshelltest PRIVATE OKULAR_BINARY="$<TARGET_FILE:okular>")

    if (HAVE_X11)
        target_link_libraries(mainshelltest Qt${OKULAIR_QT_MAJOR}::GuiPrivate)
    endif()
endif()

if(BUILD_DESKTOP)
    ecm_add_test(annotationtoolbartest.cpp ../shell/okular_main.cpp ../shell/shellutils.cpp ../shell/shell.cpp ../shell/welcomescreen.cpp ../gui/recentitemsmodel.cpp closedialoghelper.cpp ../shell/welcomescreen.ui
        TEST_NAME "annotationtoolbartest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test okularpart
    )

    if (HAVE_X11)
        target_link_libraries(annotationtoolbartest Qt${OKULAIR_QT_MAJOR}::GuiPrivate)
    endif()
endif()

ecm_add_test(generatorstest.cpp
    TEST_NAME "generatorstest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test KF${OKULAIR_QT_MAJOR}::CoreAddons okularcore
)
target_compile_definitions(generatorstest PRIVATE GENERATORS_BUILD_DIR="${CMAKE_BINARY_DIR}/generators")

ecm_add_test(signatureformtest.cpp
    TEST_NAME "signatureformtest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test okularcore
)

find_package(Discount)

if(Discount_FOUND)
    ecm_add_test(markdowntest.cpp ../generators/markdown/converter.cpp
        TEST_NAME "markdowntest"
        LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test okularcore KF${OKULAIR_QT_MAJOR}::I18n PkgConfig::Discount
    )
endif()

ecm_add_test(toggleactionmenutest.cpp ../part/toggleactionmenu.cpp
    TEST_NAME "toggleactionmenutest"
    LINK_LIBRARIES Qt${OKULAIR_QT_MAJOR}::Test KF${OKULAIR_QT_MAJOR}::WidgetsAddons
)
