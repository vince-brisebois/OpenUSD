#!/pxrpythonsubst
#
# Copyright 2026 Pixar
#
# Licensed under the terms set forth in the LICENSE.txt file available at
# https://openusd.org/license.

import unittest
from pxr import Sdf, Usd, UsdGeom, UsdVol


class TestUsdVolParticleFieldColorSpace(unittest.TestCase):
    def test_GaussianSplatInheritanceAndOverrides(self):
        stage = Usd.Stage.CreateInMemory()
        root = UsdGeom.Xform.Define(stage, '/Root').GetPrim()
        Usd.ColorSpaceAPI.Apply(root).CreateColorSpaceNameAttr('lin_ap1_scene')
        splat = UsdVol.ParticleField3DGaussianSplat.Define(stage, '/Root/Splat')
        prim = splat.GetPrim()
        Usd.ColorSpaceAPI.Apply(prim).CreateColorSpaceNameAttr('lin_rec2020_scene')

        for name, valueType in (
                ('radiance:sphericalHarmonicsCoefficients',
                 Sdf.ValueTypeNames.Float3Array),
                ('radiance:sphericalHarmonicsCoefficientsh',
                 Sdf.ValueTypeNames.Half3Array)):
            attr = prim.GetAttribute(name)
            self.assertEqual(attr.GetTypeName(), valueType)
            self.assertFalse(attr.HasAuthoredMetadata('colorSpace'))
            self.assertEqual(attr.GetColorSpace(), '')
            self.assertEqual(Usd.ColorSpaceAPI.ComputeColorSpaceName(attr, None),
                             'lin_rec2020_scene')
            attr.SetColorSpace('srgb_rec709_scene')
            self.assertEqual(Usd.ColorSpaceAPI.ComputeColorSpaceName(attr, None),
                             'srgb_rec709_scene')
            attr.ClearColorSpace()
            self.assertEqual(Usd.ColorSpaceAPI.ComputeColorSpaceName(attr, None),
                             'lin_rec2020_scene')

        self.assertEqual(Usd.ColorSpaceAPI.ComputeColorSpaceName(
            splat.GetDisplayColorAttr(), None), 'lin_rec2020_scene')

    def test_GenericSHInheritsColorSpace(self):
        stage = Usd.Stage.CreateInMemory()
        root = UsdGeom.Xform.Define(stage, '/Root').GetPrim()
        field = UsdVol.ParticleField.Define(stage, '/Root/Field')
        sh = UsdVol.ParticleFieldSphericalHarmonicsAttributeAPI.Apply(field.GetPrim())
        for attr in (sh.GetRadianceSphericalHarmonicsCoefficientsAttr(),
                     sh.GetRadianceSphericalHarmonicsCoefficientshAttr()):
            self.assertEqual(attr.GetColorSpace(), '')
            self.assertEqual(Usd.ColorSpaceAPI.ComputeColorSpaceName(attr, None), '')
        Usd.ColorSpaceAPI.Apply(root).CreateColorSpaceNameAttr('lin_ap1_scene')
        for attr in (sh.GetRadianceSphericalHarmonicsCoefficientsAttr(),
                     sh.GetRadianceSphericalHarmonicsCoefficientshAttr()):
            self.assertEqual(Usd.ColorSpaceAPI.ComputeColorSpaceName(attr, None),
                             'lin_ap1_scene')


if __name__ == '__main__':
    unittest.main()
