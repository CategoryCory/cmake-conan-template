install(
    TARGETS cmake-conan-template_exe
    RUNTIME COMPONENT cmake-conan-template_Runtime
)

if(PROJECT_IS_TOP_LEVEL)
  include(CPack)
endif()
