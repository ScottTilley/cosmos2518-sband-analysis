add_library(cosmos2518_support SHARED main.cpp)
target_compile_features(cosmos2518_support PRIVATE cxx_std_17)
target_link_libraries(cosmos2518_support PUBLIC satdump_core)
install(TARGETS cosmos2518_support DESTINATION ${CMAKE_INSTALL_LIBDIR}/satdump/plugins)
