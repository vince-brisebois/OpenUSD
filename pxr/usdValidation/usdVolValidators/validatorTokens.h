//
// Copyright 2026 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//

#ifndef PXR_USD_VALIDATION_USD_VOL_VALIDATORS_VALIDATOR_TOKENS_H
#define PXR_USD_VALIDATION_USD_VOL_VALIDATORS_VALIDATOR_TOKENS_H

/// \file

#include "pxr/pxr.h"
#include "pxr/base/tf/staticTokens.h"
#include "pxr/usdValidation/usdVolValidators/api.h"

PXR_NAMESPACE_OPEN_SCOPE

#define USD_VOL_VALIDATOR_NAME_TOKENS                                        \
    ((sphericalHarmonicsColorSpace,                                          \
      "usdVolValidators:SphericalHarmonicsColorSpace"))

#define USD_VOL_VALIDATOR_KEYWORD_TOKENS (UsdVolValidators)

#define USD_VOL_VALIDATION_ERROR_NAME_TOKENS                                 \
    ((undefinedColorSpace, "UndefinedColorSpace"))

/// \def USD_VOL_VALIDATOR_NAME_TOKENS
/// Tokens for validator names. Note that for plugin-provided validators,
/// names must be prefixed by usdVolValidators:, the name of this plugin.
TF_DECLARE_PUBLIC_TOKENS(UsdVolValidatorNameTokens, USDVOLVALIDATORS_API,
                         USD_VOL_VALIDATOR_NAME_TOKENS);

/// \def USD_VOL_VALIDATOR_KEYWORD_TOKENS
/// Keyword tokens associated with validators in the usdVolValidators
/// plugin.
TF_DECLARE_PUBLIC_TOKENS(UsdVolValidatorKeywordTokens,
                         USDVOLVALIDATORS_API,
                         USD_VOL_VALIDATOR_KEYWORD_TOKENS);

/// \def USD_VOL_VALIDATION_ERROR_NAME_TOKENS
/// Tokens for validation error identifiers.
TF_DECLARE_PUBLIC_TOKENS(UsdVolValidationErrorNameTokens,
                         USDVOLVALIDATORS_API,
                         USD_VOL_VALIDATION_ERROR_NAME_TOKENS);

PXR_NAMESPACE_CLOSE_SCOPE

#endif
