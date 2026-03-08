zephyr_library()

if(CONFIG_GPIO)
  zephyr_library_sources(gpio_armfly_hc574.c)
endif()

set(DTC_EXTRA_CPPFLAGS
    "${DTC_EXTRA_CPPFLAGS} -I${CMAKE_CURRENT_SOURCE_DIR}/dts/bindings")
