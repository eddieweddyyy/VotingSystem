# Copyright (C) 2024 The Qt Company Ltd.
# SPDX-License-Identifier: BSD-3-Clause


####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was QtModuleConfigPrivate.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

macro(check_required_components _NAME)
  foreach(comp ${${_NAME}_FIND_COMPONENTS})
    if(NOT ${_NAME}_${comp}_FOUND)
      if(${_NAME}_FIND_REQUIRED_${comp})
        set(${_NAME}_FOUND FALSE)
      endif()
    endif()
  endforeach()
endmacro()

####################################################################################

cmake_minimum_required(VERSION 3.16...3.21)

include(CMakeFindDependencyMacro)

# Find required dependencies, if any.
if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateDependencies.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateDependencies.cmake")
    _qt_internal_suggest_dependency_debugging(CoapPrivate
        __qt_CoapPrivate_pkg ${CMAKE_FIND_PACKAGE_NAME}_NOT_FOUND_MESSAGE)
endif()

# If *ConfigDependencies.cmake exists, the variable value will be defined there.
# Don't override it in that case.
if(NOT DEFINED "Qt6CoapPrivate_FOUND")
    set("Qt6CoapPrivate_FOUND" TRUE)
endif()

if(NOT __qt_Coap_always_load_private_module)
    _qt_internal_show_private_module_warning(CoapPrivate)
endif()

if(NOT QT_NO_CREATE_TARGETS AND Qt6CoapPrivate_FOUND)
    include("${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateTargets.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateAdditionalTargetInfo.cmake")
    include("${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateExtraProperties.cmake"
        OPTIONAL)
endif()

if(TARGET Qt6::CoapPrivate)
    if(NOT QT_NO_CREATE_VERSIONLESS_TARGETS)
        if(CMAKE_VERSION VERSION_LESS 3.18 OR QT_USE_OLD_VERSION_LESS_TARGETS)
            include("${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateVersionlessTargets.cmake")
        else()
            include("${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateVersionlessAliasTargets.cmake")
        endif()
    endif()
else()
    set(Qt6CoapPrivate_FOUND FALSE)
    if(NOT DEFINED Qt6CoapPrivate_NOT_FOUND_MESSAGE)
        set(Qt6CoapPrivate_NOT_FOUND_MESSAGE
            "Target \"Qt6::CoapPrivate\" was not found.")

        if(QT_NO_CREATE_TARGETS)
            string(APPEND Qt6CoapPrivate_NOT_FOUND_MESSAGE
                "Possibly due to QT_NO_CREATE_TARGETS being set to TRUE and thus "
                "${CMAKE_CURRENT_LIST_DIR}/Qt6CoapPrivateTargets.cmake was not "
                "included to define the target.")
        endif()
    endif()
endif()
