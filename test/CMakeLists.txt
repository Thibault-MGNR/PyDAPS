include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
)
# Évite d'écraser les settings CRT du projet parent sous Windows/CI mixte
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(unit_tests 
    unit/test_geoUtilsHost.cpp
    unit/test_sparseMatrixCSR.cpp
)

target_link_libraries(unit_tests PRIVATE
    fvm_core
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(unit_tests)