if(TARGET options_interface)
  return()
endif()

add_library(options_interface INTERFACE)

target_compile_features(options_interface INTERFACE cxx_std_20)

if(NOT MSVC)
  target_compile_options(options_interface INTERFACE
    -fno-exceptions -fno-rtti -fno-omit-frame-pointer
  )
endif()


