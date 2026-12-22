set(PXR_PREFIX pxr/usdValidation)
set(PXR_PACKAGE usdVolValidators)

pxr_library(usdVolValidators
    LIBRARIES
        tf
        sdf
        usd
        usdVol
        usdValidation

    PUBLIC_CLASSES
        validatorTokens

    PUBLIC_HEADERS
        api.h

    CPPFILES
        validators.cpp

    RESOURCE_FILES
        plugInfo.json

    DISABLE_PRECOMPILED_HEADERS
)

pxr_build_test(testUsdVolValidators
    LIBRARIES
        tf
        sdf
        usd
        usdVol
        usdValidation
        usdVolValidators
    CPPFILES
        testenv/testUsdVolValidators.cpp
)

# Tests that rely on plugins aren't currently supported in static builds.
if (BUILD_SHARED_LIBS)
    pxr_register_test(testUsdVolValidators
        COMMAND "${CMAKE_INSTALL_PREFIX}/tests/testUsdVolValidators"
        EXPECTED_RETURN_CODE 0
    )
endif()
