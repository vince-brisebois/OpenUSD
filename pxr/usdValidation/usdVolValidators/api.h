//
// Copyright 2026 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#ifndef PXR_USD_VALIDATION_USD_VOL_VALIDATORS_API_H
#define PXR_USD_VALIDATION_USD_VOL_VALIDATORS_API_H

#include "pxr/base/arch/export.h"

#if defined(PXR_STATIC)
#   define USDVOLVALIDATORS_API
#   define USDVOLVALIDATORS_API_TEMPLATE_CLASS(...)
#   define USDVOLVALIDATORS_API_TEMPLATE_STRUCT(...)
#   define USDVOLVALIDATORS_API_LOCAL
#else
#   if defined(USDVOLVALIDATORS_EXPORTS)
#       define USDVOLVALIDATORS_API ARCH_EXPORT
#       define USDVOLVALIDATORS_API_TEMPLATE_CLASS(...)                    \
           ARCH_EXPORT_TEMPLATE(class, __VA_ARGS__)
#       define USDVOLVALIDATORS_API_TEMPLATE_STRUCT(...)                   \
           ARCH_EXPORT_TEMPLATE(struct, __VA_ARGS__)
#   else
#       define USDVOLVALIDATORS_API ARCH_IMPORT
#       define USDVOLVALIDATORS_API_TEMPLATE_CLASS(...)                    \
           ARCH_IMPORT_TEMPLATE(class, __VA_ARGS__)
#       define USDVOLVALIDATORS_API_TEMPLATE_STRUCT(...)                   \
           ARCH_IMPORT_TEMPLATE(struct, __VA_ARGS__)
#   endif
#       define USDVOLVALIDATORS_API_LOCAL ARCH_HIDDEN
#endif

#endif
