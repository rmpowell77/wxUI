cmake_minimum_required(VERSION 3.28)

if(NOT WXUI_FETCH_WXWIDGETS)
  find_package(Catch2 CONFIG REQUIRED)
endif()

add_executable(wxUI_Tests
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_BitmapTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_BitmapButtonTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_BitmapComboBoxTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_BitmapToggleButtonTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_BookCtrlTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_ButtonTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_CheckBoxTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_ChoiceTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_ComboBoxTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_ColorPickerCtrlTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_CustomTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_FactoryTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_ForEachTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_GaugeTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_GetterSetterTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_HSplitterTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_HyperlinkTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_LayoutTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_LayoutIfTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_LineTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_ListBoxTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_MacroHygieneTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_MenuTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_RadioBoxTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_SpinCtrlTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_SliderTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_Tests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_TextCtrlTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_TextTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_TreeListTests.cpp
  ${CMAKE_CURRENT_SOURCE_DIR}/wxUI_VSplitterTests.cpp
)

wxUI_SetupCompilerForTarget(wxUI_Tests)

target_link_libraries(
  wxUI_Tests
  PRIVATE
  Catch2::Catch2WithMain
  wx::core
  wxUI::wxUI
)

if(DEFINED WXUI_COMPAT_CONFIGURATION)
  if(NOT WXUI_FETCH_WXWIDGETS)
    message(FATAL_ERROR "Compatibility configurations require WXUI_FETCH_WXWIDGETS")
  endif()

  add_executable(wxUI_CompatConfig wxUI_CompatConfig.cpp)
  target_link_libraries(wxUI_CompatConfig PRIVATE wx::core)

  if(WXUI_COMPAT_CONFIGURATION STREQUAL "stl-32")
    target_compile_definitions(wxUI_CompatConfig PRIVATE WXUI_EXPECT_STL_32)
  elseif(WXUI_COMPAT_CONFIGURATION STREQUAL "std-33")
    target_compile_definitions(wxUI_CompatConfig PRIVATE WXUI_EXPECT_STD_33)
  elseif(WXUI_COMPAT_CONFIGURATION STREQUAL "utf8")
    target_compile_definitions(wxUI_CompatConfig PRIVATE WXUI_EXPECT_UTF8)
  elseif(NOT WXUI_COMPAT_CONFIGURATION STREQUAL "default"
         AND NOT WXUI_COMPAT_CONFIGURATION STREQUAL "windows-shared")
    message(FATAL_ERROR "Unknown compatibility configuration: ${WXUI_COMPAT_CONFIGURATION}")
  endif()

  get_target_property(wx_core_type wx::core TYPE)
  if(WXUI_COMPAT_CONFIGURATION STREQUAL "windows-shared")
    if(NOT wx_core_type STREQUAL "SHARED_LIBRARY")
      message(FATAL_ERROR "Expected shared wxWidgets, got ${wx_core_type}")
    endif()
    file(GENERATE OUTPUT "${CMAKE_BINARY_DIR}/wxwidgets-runtime-dir-$<CONFIG>.txt"
         CONTENT "$<TARGET_FILE_DIR:wx::core>")
  elseif(NOT wx_core_type STREQUAL "STATIC_LIBRARY")
    message(FATAL_ERROR "Expected static wxWidgets, got ${wx_core_type}")
  endif()
  message(STATUS "Compatibility configuration ${WXUI_COMPAT_CONFIGURATION}: wx::core is ${wx_core_type}")
  add_test(NAME wxWidgetsConfiguration COMMAND wxUI_CompatConfig)
endif()
