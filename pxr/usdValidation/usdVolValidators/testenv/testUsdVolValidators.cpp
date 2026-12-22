//
// Copyright 2026 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//

#include "pxr/base/gf/vec3f.h"
#include "pxr/base/gf/vec3h.h"
#include "pxr/base/vt/array.h"
#include "pxr/usd/usd/colorSpaceAPI.h"
#include "pxr/usd/usd/stage.h"
#include "pxr/usd/usdVol/particleField3DGaussianSplat.h"
#include "pxr/usd/usdVol/particleFieldSphericalHarmonicsAttributeAPI.h"
#include "pxr/usdValidation/usdValidation/context.h"
#include "pxr/usdValidation/usdVolValidators/validatorTokens.h"

PXR_NAMESPACE_USING_DIRECTIVE

int
main()
{
    const UsdValidationContext context(
        TfTokenVector{UsdVolValidatorKeywordTokens->UsdVolValidators});
    const UsdStageRefPtr stage = UsdStage::CreateInMemory();
    const UsdPrim root = stage->DefinePrim(SdfPath("/Root"));
    const UsdPrim prim = UsdVolParticleField3DGaussianSplat::Define(
        stage, SdfPath("/Root/Splat")).GetPrim();
    const UsdVolParticleFieldSphericalHarmonicsAttributeAPI sh(prim);
    const UsdAttribute floats =
        sh.GetRadianceSphericalHarmonicsCoefficientsAttr();
    const UsdAttribute halves =
        sh.GetRadianceSphericalHarmonicsCoefficientshAttr();

    const auto checkWarning = [&](const UsdAttribute &attr) {
        const UsdValidationErrorVector errors = context.Validate(stage);
        TF_AXIOM(errors.size() == 1);
        TF_AXIOM(errors[0].GetType() == UsdValidationErrorType::Warn);
        TF_AXIOM(errors[0].GetName() ==
                 UsdVolValidationErrorNameTokens->undefinedColorSpace);
        TF_AXIOM(errors[0].GetSites().size() == 1);
        TF_AXIOM(errors[0].GetSites()[0].GetProperty() == attr);
    };

    // Unauthored coefficients need no color space.
    TF_AXIOM(context.Validate(stage).empty());
    // Set the color space directly to clear the float warning.
    TF_AXIOM(floats.Set(VtVec3fArray(1, GfVec3f(1))));
    checkWarning(floats);
    floats.SetColorSpace(TfToken("srgb_rec709_scene"));
    TF_AXIOM(context.Validate(stage).empty());

    // Inherit the color space from the root to clear the half warning.
    TF_AXIOM(halves.Set(VtVec3hArray(1, GfVec3h(1))));
    checkWarning(halves);
    UsdColorSpaceAPI::Apply(root).CreateColorSpaceNameAttr(
        VtValue(TfToken("lin_ap1_scene")));
    TF_AXIOM(context.Validate(stage).empty());

    // An undefined attribute color space overrides the inherited one.
    halves.SetColorSpace(TfToken("undefined_space"));
    checkWarning(halves);
    return 0;
}
