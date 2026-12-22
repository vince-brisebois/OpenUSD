//
// Copyright 2026 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//

#include "pxr/base/tf/stringUtils.h"
#include "pxr/usd/usd/colorSpaceAPI.h"
#include "pxr/usd/usdVol/particleFieldSphericalHarmonicsAttributeAPI.h"
#include "pxr/usdValidation/usdValidation/error.h"
#include "pxr/usdValidation/usdValidation/registry.h"
#include "pxr/usdValidation/usdVolValidators/validatorTokens.h"

PXR_NAMESPACE_OPEN_SCOPE

static UsdValidationErrorVector
_SphericalHarmonicsColorSpace(
    const UsdPrim &prim, const UsdValidationTimeRange & /*timeRange*/)
{
    UsdValidationErrorVector errors;
    const UsdVolParticleFieldSphericalHarmonicsAttributeAPI sh(prim);
    if (!sh) {
        return errors;
    }

    for (const UsdAttribute &attr :
         {sh.GetRadianceSphericalHarmonicsCoefficientsAttr(),
          sh.GetRadianceSphericalHarmonicsCoefficientshAttr()}) {
        if (!attr.HasAuthoredValue()) {
            continue;
        }
        const TfToken name = UsdColorSpaceAPI::ComputeColorSpaceName(attr);
        if (!UsdColorSpaceAPI::IsValidColorSpaceName(prim, name)) {
            errors.emplace_back(
                UsdVolValidationErrorNameTokens->undefinedColorSpace,
                UsdValidationErrorType::Warn,
                UsdValidationErrorSites {
                    UsdValidationErrorSite(prim.GetStage(), attr.GetPath()) },
                TfStringPrintf(
                    "<%s> has no defined color space for reconstructed RGB. "
                    "Set colorSpace on the attribute or apply ColorSpaceAPI "
                    "on the prim or an ancestor.", attr.GetPath().GetText()));
        }
    }
    return errors;
}

TF_REGISTRY_FUNCTION(UsdValidationRegistry)
{
    UsdValidationRegistry::GetInstance().RegisterPluginValidator(
        UsdVolValidatorNameTokens->sphericalHarmonicsColorSpace,
        _SphericalHarmonicsColorSpace);
}

PXR_NAMESPACE_CLOSE_SCOPE
