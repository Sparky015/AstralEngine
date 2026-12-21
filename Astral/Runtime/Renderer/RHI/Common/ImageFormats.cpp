/**
* @file ImageFormats.cpp
* @author Andrew Fagan
* @date 7/23/25
*/

#include "ImageFormats.h"

namespace Astral {

    uint32 GetBytesPerTexel(ImageFormat imageFormat)
    {
        switch (imageFormat)
        {
            case ImageFormat::UNDEFINED:                            return 0;

            case ImageFormat::R4G4_UNORM_PACK8:                     return 1;

            case ImageFormat::R4G4B4A4_UNORM_PACK16:                return 2;
            case ImageFormat::B4G4R4A4_UNORM_PACK16:                return 2;
            case ImageFormat::R5G6B5_UNORM_PACK16:                  return 2;
            case ImageFormat::B5G6R5_UNORM_PACK16:                  return 2;
            case ImageFormat::R5G5B5A1_UNORM_PACK16:                return 2;
            case ImageFormat::B5G5R5A1_UNORM_PACK16:                return 2;
            case ImageFormat::A1R5G5B5_UNORM_PACK16:                return 2;

            case ImageFormat::R8_UNORM:                             return 1;
            case ImageFormat::R8_SNORM:                             return 1;
            case ImageFormat::R8_USCALED:                           return 1;
            case ImageFormat::R8_SSCALED:                           return 1;
            case ImageFormat::R8_UINT:                              return 1;
            case ImageFormat::R8_SINT:                              return 1;
            case ImageFormat::R8_SRGB:                              return 1;

            case ImageFormat::R8G8_UNORM:                           return 2;
            case ImageFormat::R8G8_SNORM:                           return 2;
            case ImageFormat::R8G8_USCALED:                         return 2;
            case ImageFormat::R8G8_SSCALED:                         return 2;
            case ImageFormat::R8G8_UINT:                            return 2;
            case ImageFormat::R8G8_SINT:                            return 2;
            case ImageFormat::R8G8_SRGB:                            return 2;

            case ImageFormat::R8G8B8_UNORM:                         return 3;
            case ImageFormat::R8G8B8_SNORM:                         return 3;
            case ImageFormat::R8G8B8_USCALED:                       return 3;
            case ImageFormat::R8G8B8_SSCALED:                       return 3;
            case ImageFormat::R8G8B8_UINT:                          return 3;
            case ImageFormat::R8G8B8_SINT:                          return 3;
            case ImageFormat::R8G8B8_SRGB:                          return 3;

            case ImageFormat::B8G8R8_UNORM:                         return 3;
            case ImageFormat::B8G8R8_SNORM:                         return 3;
            case ImageFormat::B8G8R8_USCALED:                       return 3;
            case ImageFormat::B8G8R8_SSCALED:                       return 3;
            case ImageFormat::B8G8R8_UINT:                          return 3;
            case ImageFormat::B8G8R8_SINT:                          return 3;
            case ImageFormat::B8G8R8_SRGB:                          return 3;

            case ImageFormat::R8G8B8A8_UNORM:                       return 4;
            case ImageFormat::R8G8B8A8_SNORM:                       return 4;
            case ImageFormat::R8G8B8A8_USCALED:                     return 4;
            case ImageFormat::R8G8B8A8_SSCALED:                     return 4;
            case ImageFormat::R8G8B8A8_UINT:                        return 4;
            case ImageFormat::R8G8B8A8_SINT:                        return 4;
            case ImageFormat::R8G8B8A8_SRGB:                        return 4;

            case ImageFormat::B8G8R8A8_UNORM:                       return 4;
            case ImageFormat::B8G8R8A8_SNORM:                       return 4;
            case ImageFormat::B8G8R8A8_USCALED:                     return 4;
            case ImageFormat::B8G8R8A8_SSCALED:                     return 4;
            case ImageFormat::B8G8R8A8_UINT:                        return 4;
            case ImageFormat::B8G8R8A8_SINT:                        return 4;
            case ImageFormat::B8G8R8A8_SRGB:                        return 4;

            case ImageFormat::A8B8G8R8_UNORM_PACK32:                return 4;
            case ImageFormat::A8B8G8R8_SNORM_PACK32:                return 4;
            case ImageFormat::A8B8G8R8_USCALED_PACK32:              return 4;
            case ImageFormat::A8B8G8R8_SSCALED_PACK32:              return 4;
            case ImageFormat::A8B8G8R8_UINT_PACK32:                 return 4;
            case ImageFormat::A8B8G8R8_SINT_PACK32:                 return 4;
            case ImageFormat::A8B8G8R8_SRGB_PACK32:                 return 4;

            case ImageFormat::A2R10G10B10_UNORM_PACK32:             return 4;
            case ImageFormat::A2R10G10B10_SNORM_PACK32:             return 4;
            case ImageFormat::A2R10G10B10_USCALED_PACK32:           return 4;
            case ImageFormat::A2R10G10B10_SSCALED_PACK32:           return 4;
            case ImageFormat::A2R10G10B10_UINT_PACK32:              return 4;
            case ImageFormat::A2R10G10B10_SINT_PACK32:              return 4;
            case ImageFormat::A2B10G10R10_UNORM_PACK32:             return 4;
            case ImageFormat::A2B10G10R10_SNORM_PACK32:             return 4;
            case ImageFormat::A2B10G10R10_USCALED_PACK32:           return 4;
            case ImageFormat::A2B10G10R10_SSCALED_PACK32:           return 4;
            case ImageFormat::A2B10G10R10_UINT_PACK32:              return 4;
            case ImageFormat::A2B10G10R10_SINT_PACK32:              return 4;

            case ImageFormat::R16_UNORM:                            return 2;
            case ImageFormat::R16_SNORM:                            return 2;
            case ImageFormat::R16_USCALED:                          return 2;
            case ImageFormat::R16_SSCALED:                          return 2;
            case ImageFormat::R16_UINT:                             return 2;
            case ImageFormat::R16_SINT:                             return 2;
            case ImageFormat::R16_SFLOAT:                           return 2;

            case ImageFormat::R16G16_UNORM:                         return 4;
            case ImageFormat::R16G16_SNORM:                         return 4;
            case ImageFormat::R16G16_USCALED:                       return 4;
            case ImageFormat::R16G16_SSCALED:                       return 4;
            case ImageFormat::R16G16_UINT:                          return 4;
            case ImageFormat::R16G16_SINT:                          return 4;
            case ImageFormat::R16G16_SFLOAT:                        return 4;

            case ImageFormat::R16G16B16_UNORM:                      return 6;
            case ImageFormat::R16G16B16_SNORM:                      return 6;
            case ImageFormat::R16G16B16_USCALED:                    return 6;
            case ImageFormat::R16G16B16_SSCALED:                    return 6;
            case ImageFormat::R16G16B16_UINT:                       return 6;
            case ImageFormat::R16G16B16_SINT:                       return 6;
            case ImageFormat::R16G16B16_SFLOAT:                     return 6;

            case ImageFormat::R16G16B16A16_UNORM:                   return 8;
            case ImageFormat::R16G16B16A16_SNORM:                   return 8;
            case ImageFormat::R16G16B16A16_USCALED:                 return 8;
            case ImageFormat::R16G16B16A16_SSCALED:                 return 8;
            case ImageFormat::R16G16B16A16_UINT:                    return 8;
            case ImageFormat::R16G16B16A16_SINT:                    return 8;
            case ImageFormat::R16G16B16A16_SFLOAT:                  return 8;

            case ImageFormat::R32_UINT:                             return 4;
            case ImageFormat::R32_SINT:                             return 4;
            case ImageFormat::R32_SFLOAT:                           return 4;

            case ImageFormat::R32G32_UINT:                          return 8;
            case ImageFormat::R32G32_SINT:                          return 8;
            case ImageFormat::R32G32_SFLOAT:                        return 8;

            case ImageFormat::R32G32B32_UINT:                       return 12;
            case ImageFormat::R32G32B32_SINT:                       return 12;
            case ImageFormat::R32G32B32_SFLOAT:                     return 12;

            case ImageFormat::R32G32B32A32_UINT:                    return 16;
            case ImageFormat::R32G32B32A32_SINT:                    return 16;
            case ImageFormat::R32G32B32A32_SFLOAT:                  return 16;

            case ImageFormat::R64_UINT:                             return 8;
            case ImageFormat::R64_SINT:                             return 8;
            case ImageFormat::R64_SFLOAT:                           return 8;

            case ImageFormat::R64G64_UINT:                          return 16;
            case ImageFormat::R64G64_SINT:                          return 16;
            case ImageFormat::R64G64_SFLOAT:                        return 16;

            case ImageFormat::R64G64B64_UINT:                       return 24;
            case ImageFormat::R64G64B64_SINT:                       return 24;
            case ImageFormat::R64G64B64_SFLOAT:                     return 24;

            case ImageFormat::R64G64B64A64_UINT:                    return 32;
            case ImageFormat::R64G64B64A64_SINT:                    return 32;
            case ImageFormat::R64G64B64A64_SFLOAT:                  return 32;

            case ImageFormat::B10G11R11_UFLOAT_PACK32:              return 4;
            case ImageFormat::E5B9G9R9_UFLOAT_PACK32:               return 4;
            case ImageFormat::D16_UNORM:                            return 2;
            case ImageFormat::X8_D24_UNORM_PACK32:                  return 4;

            case ImageFormat::D32_SFLOAT:                           return 4;
            case ImageFormat::S8_UINT:                              return 1;
            case ImageFormat::D16_UNORM_S8_UINT:                    return 3;
            case ImageFormat::D24_UNORM_S8_UINT:                    return 4;
            case ImageFormat::D32_SFLOAT_S8_UINT:                   return 5;

            case ImageFormat::BC1_RGB_UNORM_BLOCK:                  return 8;
            case ImageFormat::BC1_RGB_SRGB_BLOCK:                   return 8;
            case ImageFormat::BC1_RGBA_UNORM_BLOCK:                 return 8;
            case ImageFormat::BC1_RGBA_SRGB_BLOCK:                  return 8;
            case ImageFormat::BC2_UNORM_BLOCK:                      return 16;
            case ImageFormat::BC2_SRGB_BLOCK:                       return 16;
            case ImageFormat::BC3_UNORM_BLOCK:                      return 16;
            case ImageFormat::BC3_SRGB_BLOCK:                       return 16;
            case ImageFormat::BC4_UNORM_BLOCK:                      return 8;
            case ImageFormat::BC4_SNORM_BLOCK:                      return 8;
            case ImageFormat::BC5_UNORM_BLOCK:                      return 16;
            case ImageFormat::BC5_SNORM_BLOCK:                      return 16;
            case ImageFormat::BC6H_UFLOAT_BLOCK:                    return 16;
            case ImageFormat::BC6H_SFLOAT_BLOCK:                    return 16;
            case ImageFormat::BC7_UNORM_BLOCK:                      return 16;
            case ImageFormat::BC7_SRGB_BLOCK:                       return 16;

            case ImageFormat::ETC2_R8G8B8_UNORM_BLOCK:              return 8;
            case ImageFormat::ETC2_R8G8B8_SRGB_BLOCK:               return 8;
            case ImageFormat::ETC2_R8G8B8A1_UNORM_BLOCK:            return 8;
            case ImageFormat::ETC2_R8G8B8A1_SRGB_BLOCK:             return 8;
            case ImageFormat::ETC2_R8G8B8A8_UNORM_BLOCK:            return 16;
            case ImageFormat::ETC2_R8G8B8A8_SRGB_BLOCK:             return 16;

            case ImageFormat::EAC_R11_UNORM_BLOCK:                  return 8;
            case ImageFormat::EAC_R11_SNORM_BLOCK:                  return 8;
            case ImageFormat::EAC_R11G11_UNORM_BLOCK:               return 16;
            case ImageFormat::EAC_R11G11_SNORM_BLOCK:               return 16;

            case ImageFormat::ASTC_4x4_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_4x4_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_5x4_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_5x4_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_5x5_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_5x5_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_6x5_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_6x5_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_6x6_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_6x6_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_8x5_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_8x5_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_8x6_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_8x6_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_8x8_UNORM_BLOCK:                 return 16;
            case ImageFormat::ASTC_8x8_SRGB_BLOCK:                  return 16;
            case ImageFormat::ASTC_10x5_UNORM_BLOCK:                return 16;
            case ImageFormat::ASTC_10x5_SRGB_BLOCK:                 return 16;
            case ImageFormat::ASTC_10x6_UNORM_BLOCK:                return 16;
            case ImageFormat::ASTC_10x6_SRGB_BLOCK:                 return 16;
            case ImageFormat::ASTC_10x8_UNORM_BLOCK:                return 16;
            case ImageFormat::ASTC_10x8_SRGB_BLOCK:                 return 16;
            case ImageFormat::ASTC_10x10_UNORM_BLOCK:               return 16;
            case ImageFormat::ASTC_10x10_SRGB_BLOCK:                return 16;
            case ImageFormat::ASTC_12x10_UNORM_BLOCK:               return 16;
            case ImageFormat::ASTC_12x10_SRGB_BLOCK:                return 16;
            case ImageFormat::ASTC_12x12_UNORM_BLOCK:               return 16;
            case ImageFormat::ASTC_12x12_SRGB_BLOCK:                return 16;

            case ImageFormat::A4R4G4B4_UNORM_PACK16:                return 2;
            case ImageFormat::A4B4G4R4_UNORM_PACK16:                return 2;
            case ImageFormat::ASTC_4x4_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_5x4_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_5x5_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_6x5_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_6x6_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_8x5_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_8x6_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_8x8_SFLOAT_BLOCK:                return 16;
            case ImageFormat::ASTC_10x5_SFLOAT_BLOCK:               return 16;
            case ImageFormat::ASTC_10x6_SFLOAT_BLOCK:               return 16;
            case ImageFormat::ASTC_10x8_SFLOAT_BLOCK:               return 16;
            case ImageFormat::ASTC_10x10_SFLOAT_BLOCK:              return 16;
            case ImageFormat::ASTC_12x10_SFLOAT_BLOCK:              return 16;
            case ImageFormat::ASTC_12x12_SFLOAT_BLOCK:              return 16;
            case ImageFormat::A1B5G5R5_UNORM_PACK16:                return 2;
            case ImageFormat::PVRTC1_2BPP_SRGB_BLOCK_IMG:           return 8;
            case ImageFormat::PVRTC1_4BPP_SRGB_BLOCK_IMG:           return 8;
            case ImageFormat::PVRTC1_2BPP_UNORM_BLOCK_IMG:          return 8;
            case ImageFormat::PVRTC1_4BPP_UNORM_BLOCK_IMG:          return 8;
            case ImageFormat::PVRTC2_2BPP_SRGB_BLOCK_IMG:           return 8;
            case ImageFormat::PVRTC2_4BPP_SRGB_BLOCK_IMG:           return 8;
            case ImageFormat::PVRTC2_2BPP_UNORM_BLOCK_IMG:          return 8;
            case ImageFormat::PVRTC2_4BPP_UNORM_BLOCK_IMG:          return 8;

            case ImageFormat::MAX_ENUM:
            default:
                AE_ERROR("Unsupported texture format given!")
                return 0;
        }
    }


    uint32 GetNumComponents(ImageFormat imageFormat)
    {
        // Reference: https://docs.vulkan.org/refpages/latest/refpages/source/VkFormat.html

        switch (imageFormat)
        {
            case ImageFormat::UNDEFINED:                            return 0;

            case ImageFormat::R4G4_UNORM_PACK8:                     return 2;

            case ImageFormat::R4G4B4A4_UNORM_PACK16:                return 4;
            case ImageFormat::B4G4R4A4_UNORM_PACK16:                return 4;
            case ImageFormat::R5G6B5_UNORM_PACK16:                  return 3;
            case ImageFormat::B5G6R5_UNORM_PACK16:                  return 3;
            case ImageFormat::R5G5B5A1_UNORM_PACK16:                return 4;
            case ImageFormat::B5G5R5A1_UNORM_PACK16:                return 4;
            case ImageFormat::A1R5G5B5_UNORM_PACK16:                return 4;

            case ImageFormat::R8_UNORM:                             return 1;
            case ImageFormat::R8_SNORM:                             return 1;
            case ImageFormat::R8_USCALED:                           return 1;
            case ImageFormat::R8_SSCALED:                           return 1;
            case ImageFormat::R8_UINT:                              return 1;
            case ImageFormat::R8_SINT:                              return 1;
            case ImageFormat::R8_SRGB:                              return 1;

            case ImageFormat::R8G8_UNORM:                           return 2;
            case ImageFormat::R8G8_SNORM:                           return 2;
            case ImageFormat::R8G8_USCALED:                         return 2;
            case ImageFormat::R8G8_SSCALED:                         return 2;
            case ImageFormat::R8G8_UINT:                            return 2;
            case ImageFormat::R8G8_SINT:                            return 2;
            case ImageFormat::R8G8_SRGB:                            return 2;

            case ImageFormat::R8G8B8_UNORM:                         return 3;
            case ImageFormat::R8G8B8_SNORM:                         return 3;
            case ImageFormat::R8G8B8_USCALED:                       return 3;
            case ImageFormat::R8G8B8_SSCALED:                       return 3;
            case ImageFormat::R8G8B8_UINT:                          return 3;
            case ImageFormat::R8G8B8_SINT:                          return 3;
            case ImageFormat::R8G8B8_SRGB:                          return 3;

            case ImageFormat::B8G8R8_UNORM:                         return 3;
            case ImageFormat::B8G8R8_SNORM:                         return 3;
            case ImageFormat::B8G8R8_USCALED:                       return 3;
            case ImageFormat::B8G8R8_SSCALED:                       return 3;
            case ImageFormat::B8G8R8_UINT:                          return 3;
            case ImageFormat::B8G8R8_SINT:                          return 3;
            case ImageFormat::B8G8R8_SRGB:                          return 3;

            case ImageFormat::R8G8B8A8_UNORM:                       return 4;
            case ImageFormat::R8G8B8A8_SNORM:                       return 4;
            case ImageFormat::R8G8B8A8_USCALED:                     return 4;
            case ImageFormat::R8G8B8A8_SSCALED:                     return 4;
            case ImageFormat::R8G8B8A8_UINT:                        return 4;
            case ImageFormat::R8G8B8A8_SINT:                        return 4;
            case ImageFormat::R8G8B8A8_SRGB:                        return 4;

            case ImageFormat::B8G8R8A8_UNORM:                       return 4;
            case ImageFormat::B8G8R8A8_SNORM:                       return 4;
            case ImageFormat::B8G8R8A8_USCALED:                     return 4;
            case ImageFormat::B8G8R8A8_SSCALED:                     return 4;
            case ImageFormat::B8G8R8A8_UINT:                        return 4;
            case ImageFormat::B8G8R8A8_SINT:                        return 4;
            case ImageFormat::B8G8R8A8_SRGB:                        return 4;

            case ImageFormat::A8B8G8R8_UNORM_PACK32:                return 4;
            case ImageFormat::A8B8G8R8_SNORM_PACK32:                return 4;
            case ImageFormat::A8B8G8R8_USCALED_PACK32:              return 4;
            case ImageFormat::A8B8G8R8_SSCALED_PACK32:              return 4;
            case ImageFormat::A8B8G8R8_UINT_PACK32:                 return 4;
            case ImageFormat::A8B8G8R8_SINT_PACK32:                 return 4;
            case ImageFormat::A8B8G8R8_SRGB_PACK32:                 return 4;

            case ImageFormat::A2R10G10B10_UNORM_PACK32:             return 4;
            case ImageFormat::A2R10G10B10_SNORM_PACK32:             return 4;
            case ImageFormat::A2R10G10B10_USCALED_PACK32:           return 4;
            case ImageFormat::A2R10G10B10_SSCALED_PACK32:           return 4;
            case ImageFormat::A2R10G10B10_UINT_PACK32:              return 4;
            case ImageFormat::A2R10G10B10_SINT_PACK32:              return 4;
            case ImageFormat::A2B10G10R10_UNORM_PACK32:             return 4;
            case ImageFormat::A2B10G10R10_SNORM_PACK32:             return 4;
            case ImageFormat::A2B10G10R10_USCALED_PACK32:           return 4;
            case ImageFormat::A2B10G10R10_SSCALED_PACK32:           return 4;
            case ImageFormat::A2B10G10R10_UINT_PACK32:              return 4;
            case ImageFormat::A2B10G10R10_SINT_PACK32:              return 4;

            case ImageFormat::R16_UNORM:                            return 1;
            case ImageFormat::R16_SNORM:                            return 1;
            case ImageFormat::R16_USCALED:                          return 1;
            case ImageFormat::R16_SSCALED:                          return 1;
            case ImageFormat::R16_UINT:                             return 1;
            case ImageFormat::R16_SINT:                             return 1;
            case ImageFormat::R16_SFLOAT:                           return 1;

            case ImageFormat::R16G16_UNORM:                         return 2;
            case ImageFormat::R16G16_SNORM:                         return 2;
            case ImageFormat::R16G16_USCALED:                       return 2;
            case ImageFormat::R16G16_SSCALED:                       return 2;
            case ImageFormat::R16G16_UINT:                          return 2;
            case ImageFormat::R16G16_SINT:                          return 2;
            case ImageFormat::R16G16_SFLOAT:                        return 2;

            case ImageFormat::R16G16B16_UNORM:                      return 3;
            case ImageFormat::R16G16B16_SNORM:                      return 3;
            case ImageFormat::R16G16B16_USCALED:                    return 3;
            case ImageFormat::R16G16B16_SSCALED:                    return 3;
            case ImageFormat::R16G16B16_UINT:                       return 3;
            case ImageFormat::R16G16B16_SINT:                       return 3;
            case ImageFormat::R16G16B16_SFLOAT:                     return 3;

            case ImageFormat::R16G16B16A16_UNORM:                   return 4;
            case ImageFormat::R16G16B16A16_SNORM:                   return 4;
            case ImageFormat::R16G16B16A16_USCALED:                 return 4;
            case ImageFormat::R16G16B16A16_SSCALED:                 return 4;
            case ImageFormat::R16G16B16A16_UINT:                    return 4;
            case ImageFormat::R16G16B16A16_SINT:                    return 4;
            case ImageFormat::R16G16B16A16_SFLOAT:                  return 4;

            case ImageFormat::R32_UINT:                             return 1;
            case ImageFormat::R32_SINT:                             return 1;
            case ImageFormat::R32_SFLOAT:                           return 1;

            case ImageFormat::R32G32_UINT:                          return 2;
            case ImageFormat::R32G32_SINT:                          return 2;
            case ImageFormat::R32G32_SFLOAT:                        return 2;

            case ImageFormat::R32G32B32_UINT:                       return 3;
            case ImageFormat::R32G32B32_SINT:                       return 3;
            case ImageFormat::R32G32B32_SFLOAT:                     return 3;

            case ImageFormat::R32G32B32A32_UINT:                    return 4;
            case ImageFormat::R32G32B32A32_SINT:                    return 4;
            case ImageFormat::R32G32B32A32_SFLOAT:                  return 4;

            case ImageFormat::R64_UINT:                             return 1;
            case ImageFormat::R64_SINT:                             return 1;
            case ImageFormat::R64_SFLOAT:                           return 1;

            case ImageFormat::R64G64_UINT:                          return 2;
            case ImageFormat::R64G64_SINT:                          return 2;
            case ImageFormat::R64G64_SFLOAT:                        return 2;

            case ImageFormat::R64G64B64_UINT:                       return 3;
            case ImageFormat::R64G64B64_SINT:                       return 3;
            case ImageFormat::R64G64B64_SFLOAT:                     return 3;

            case ImageFormat::R64G64B64A64_UINT:                    return 4;
            case ImageFormat::R64G64B64A64_SINT:                    return 4;
            case ImageFormat::R64G64B64A64_SFLOAT:                  return 4;

            case ImageFormat::B10G11R11_UFLOAT_PACK32:              return 3;
            case ImageFormat::E5B9G9R9_UFLOAT_PACK32:               return 4;
            case ImageFormat::D16_UNORM:                            return 1;
            case ImageFormat::X8_D24_UNORM_PACK32:                  return 1; // x is unused

            case ImageFormat::D32_SFLOAT:                           return 1;
            case ImageFormat::S8_UINT:                              return 1;
            case ImageFormat::D16_UNORM_S8_UINT:                    return 2;
            case ImageFormat::D24_UNORM_S8_UINT:                    return 2;
            case ImageFormat::D32_SFLOAT_S8_UINT:                   return 2;

            case ImageFormat::BC1_RGB_UNORM_BLOCK:                  return 3;
            case ImageFormat::BC1_RGB_SRGB_BLOCK:                   return 3;
            case ImageFormat::BC1_RGBA_UNORM_BLOCK:                 return 4;
            case ImageFormat::BC1_RGBA_SRGB_BLOCK:                  return 4;
            case ImageFormat::BC2_UNORM_BLOCK:                      return 4;
            case ImageFormat::BC2_SRGB_BLOCK:                       return 4;
            case ImageFormat::BC3_UNORM_BLOCK:                      return 4;
            case ImageFormat::BC3_SRGB_BLOCK:                       return 4;
            case ImageFormat::BC4_UNORM_BLOCK:                      return 1;
            case ImageFormat::BC4_SNORM_BLOCK:                      return 1;
            case ImageFormat::BC5_UNORM_BLOCK:                      return 2;
            case ImageFormat::BC5_SNORM_BLOCK:                      return 2;
            case ImageFormat::BC6H_UFLOAT_BLOCK:                    return 3;
            case ImageFormat::BC6H_SFLOAT_BLOCK:                    return 3;
            case ImageFormat::BC7_UNORM_BLOCK:                      return 4;
            case ImageFormat::BC7_SRGB_BLOCK:                       return 4;

            case ImageFormat::ETC2_R8G8B8_UNORM_BLOCK:              return 3;
            case ImageFormat::ETC2_R8G8B8_SRGB_BLOCK:               return 3;
            case ImageFormat::ETC2_R8G8B8A1_UNORM_BLOCK:            return 4;
            case ImageFormat::ETC2_R8G8B8A1_SRGB_BLOCK:             return 4;
            case ImageFormat::ETC2_R8G8B8A8_UNORM_BLOCK:            return 4;
            case ImageFormat::ETC2_R8G8B8A8_SRGB_BLOCK:             return 4;

            case ImageFormat::EAC_R11_UNORM_BLOCK:                  return 1;
            case ImageFormat::EAC_R11_SNORM_BLOCK:                  return 1;
            case ImageFormat::EAC_R11G11_UNORM_BLOCK:               return 2;
            case ImageFormat::EAC_R11G11_SNORM_BLOCK:               return 2;

            case ImageFormat::ASTC_4x4_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_4x4_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_5x4_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_5x4_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_5x5_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_5x5_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_6x5_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_6x5_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_6x6_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_6x6_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_8x5_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_8x5_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_8x6_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_8x6_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_8x8_UNORM_BLOCK:                 return 4;
            case ImageFormat::ASTC_8x8_SRGB_BLOCK:                  return 4;
            case ImageFormat::ASTC_10x5_UNORM_BLOCK:                return 4;
            case ImageFormat::ASTC_10x5_SRGB_BLOCK:                 return 4;
            case ImageFormat::ASTC_10x6_UNORM_BLOCK:                return 4;
            case ImageFormat::ASTC_10x6_SRGB_BLOCK:                 return 4;
            case ImageFormat::ASTC_10x8_UNORM_BLOCK:                return 4;
            case ImageFormat::ASTC_10x8_SRGB_BLOCK:                 return 4;
            case ImageFormat::ASTC_10x10_UNORM_BLOCK:               return 4;
            case ImageFormat::ASTC_10x10_SRGB_BLOCK:                return 4;
            case ImageFormat::ASTC_12x10_UNORM_BLOCK:               return 4;
            case ImageFormat::ASTC_12x10_SRGB_BLOCK:                return 4;
            case ImageFormat::ASTC_12x12_UNORM_BLOCK:               return 4;
            case ImageFormat::ASTC_12x12_SRGB_BLOCK:                return 4;

            case ImageFormat::A4R4G4B4_UNORM_PACK16:                return 4;
            case ImageFormat::A4B4G4R4_UNORM_PACK16:                return 4;
            case ImageFormat::ASTC_4x4_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_5x4_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_5x5_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_6x5_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_6x6_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_8x5_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_8x6_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_8x8_SFLOAT_BLOCK:                return 4;
            case ImageFormat::ASTC_10x5_SFLOAT_BLOCK:               return 4;
            case ImageFormat::ASTC_10x6_SFLOAT_BLOCK:               return 4;
            case ImageFormat::ASTC_10x8_SFLOAT_BLOCK:               return 4;
            case ImageFormat::ASTC_10x10_SFLOAT_BLOCK:              return 4;
            case ImageFormat::ASTC_12x10_SFLOAT_BLOCK:              return 4;
            case ImageFormat::ASTC_12x12_SFLOAT_BLOCK:              return 4;
            case ImageFormat::A1B5G5R5_UNORM_PACK16:                return 4;
            case ImageFormat::PVRTC1_2BPP_SRGB_BLOCK_IMG:           return 4;
            case ImageFormat::PVRTC1_4BPP_SRGB_BLOCK_IMG:           return 4;
            case ImageFormat::PVRTC1_2BPP_UNORM_BLOCK_IMG:          return 4;
            case ImageFormat::PVRTC1_4BPP_UNORM_BLOCK_IMG:          return 4;
            case ImageFormat::PVRTC2_2BPP_SRGB_BLOCK_IMG:           return 4;
            case ImageFormat::PVRTC2_4BPP_SRGB_BLOCK_IMG:           return 4;
            case ImageFormat::PVRTC2_2BPP_UNORM_BLOCK_IMG:          return 4;
            case ImageFormat::PVRTC2_4BPP_UNORM_BLOCK_IMG:          return 4;

            case ImageFormat::MAX_ENUM:
            default:
                AE_ERROR("Unsupported texture format given!")
                return 0;
        }
    }


    bool IsCompressed(ImageFormat format)
    {
       switch (format)
        {
            case ImageFormat::BC1_RGB_UNORM_BLOCK:
            case ImageFormat::BC1_RGB_SRGB_BLOCK:
            case ImageFormat::BC1_RGBA_UNORM_BLOCK:
            case ImageFormat::BC1_RGBA_SRGB_BLOCK:
            case ImageFormat::BC2_UNORM_BLOCK:
            case ImageFormat::BC2_SRGB_BLOCK:
            case ImageFormat::BC3_UNORM_BLOCK:
            case ImageFormat::BC3_SRGB_BLOCK:
            case ImageFormat::BC4_UNORM_BLOCK:
            case ImageFormat::BC4_SNORM_BLOCK:
            case ImageFormat::BC5_UNORM_BLOCK:
            case ImageFormat::BC5_SNORM_BLOCK:
            case ImageFormat::BC6H_UFLOAT_BLOCK:
            case ImageFormat::BC6H_SFLOAT_BLOCK:
            case ImageFormat::BC7_UNORM_BLOCK:
            case ImageFormat::BC7_SRGB_BLOCK:

            case ImageFormat::ETC2_R8G8B8_UNORM_BLOCK:
            case ImageFormat::ETC2_R8G8B8_SRGB_BLOCK:
            case ImageFormat::ETC2_R8G8B8A1_UNORM_BLOCK:
            case ImageFormat::ETC2_R8G8B8A1_SRGB_BLOCK:
            case ImageFormat::ETC2_R8G8B8A8_UNORM_BLOCK:
            case ImageFormat::ETC2_R8G8B8A8_SRGB_BLOCK:

            case ImageFormat::EAC_R11_UNORM_BLOCK:
            case ImageFormat::EAC_R11_SNORM_BLOCK:
            case ImageFormat::EAC_R11G11_UNORM_BLOCK:
            case ImageFormat::EAC_R11G11_SNORM_BLOCK:

            case ImageFormat::ASTC_4x4_UNORM_BLOCK:
            case ImageFormat::ASTC_4x4_SRGB_BLOCK:
            case ImageFormat::ASTC_5x4_UNORM_BLOCK:
            case ImageFormat::ASTC_5x4_SRGB_BLOCK:
            case ImageFormat::ASTC_5x5_UNORM_BLOCK:
            case ImageFormat::ASTC_5x5_SRGB_BLOCK:
            case ImageFormat::ASTC_6x5_UNORM_BLOCK:
            case ImageFormat::ASTC_6x5_SRGB_BLOCK:
            case ImageFormat::ASTC_6x6_UNORM_BLOCK:
            case ImageFormat::ASTC_6x6_SRGB_BLOCK:
            case ImageFormat::ASTC_8x5_UNORM_BLOCK:
            case ImageFormat::ASTC_8x5_SRGB_BLOCK:
            case ImageFormat::ASTC_8x6_UNORM_BLOCK:
            case ImageFormat::ASTC_8x6_SRGB_BLOCK:
            case ImageFormat::ASTC_8x8_UNORM_BLOCK:
            case ImageFormat::ASTC_8x8_SRGB_BLOCK:
            case ImageFormat::ASTC_10x5_UNORM_BLOCK:
            case ImageFormat::ASTC_10x5_SRGB_BLOCK:
            case ImageFormat::ASTC_10x6_UNORM_BLOCK:
            case ImageFormat::ASTC_10x6_SRGB_BLOCK:
            case ImageFormat::ASTC_10x8_UNORM_BLOCK:
            case ImageFormat::ASTC_10x8_SRGB_BLOCK:
            case ImageFormat::ASTC_10x10_UNORM_BLOCK:
            case ImageFormat::ASTC_10x10_SRGB_BLOCK:
            case ImageFormat::ASTC_12x10_UNORM_BLOCK:
            case ImageFormat::ASTC_12x10_SRGB_BLOCK:
            case ImageFormat::ASTC_12x12_UNORM_BLOCK:
            case ImageFormat::ASTC_12x12_SRGB_BLOCK:

            case ImageFormat::ASTC_4x4_SFLOAT_BLOCK:
            case ImageFormat::ASTC_5x4_SFLOAT_BLOCK:
            case ImageFormat::ASTC_5x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_6x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_6x6_SFLOAT_BLOCK:
            case ImageFormat::ASTC_8x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_8x6_SFLOAT_BLOCK:
            case ImageFormat::ASTC_8x8_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x6_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x8_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x10_SFLOAT_BLOCK:
            case ImageFormat::ASTC_12x10_SFLOAT_BLOCK:
            case ImageFormat::ASTC_12x12_SFLOAT_BLOCK:
            case ImageFormat::PVRTC1_2BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC1_4BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC1_2BPP_UNORM_BLOCK_IMG:
            case ImageFormat::PVRTC1_4BPP_UNORM_BLOCK_IMG:
            case ImageFormat::PVRTC2_2BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC2_4BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC2_2BPP_UNORM_BLOCK_IMG:
            case ImageFormat::PVRTC2_4BPP_UNORM_BLOCK_IMG:
               return true;

            default:
                return false;
        }
    }


	Vec2 GetCompressedFormatBlockExtent(ImageFormat format)
	{
        switch (format)
        {
            case ImageFormat::BC1_RGB_UNORM_BLOCK:                  return Vec2(4, 4);
            case ImageFormat::BC1_RGB_SRGB_BLOCK:                   return Vec2(4, 4);
            case ImageFormat::BC1_RGBA_UNORM_BLOCK:                 return Vec2(4, 4);
            case ImageFormat::BC1_RGBA_SRGB_BLOCK:                  return Vec2(4, 4);
            case ImageFormat::BC2_UNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC2_SRGB_BLOCK:                       return Vec2(4, 4);
            case ImageFormat::BC3_UNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC3_SRGB_BLOCK:                       return Vec2(4, 4);
            case ImageFormat::BC4_UNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC4_SNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC5_UNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC5_SNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC6H_UFLOAT_BLOCK:                    return Vec2(4, 4);
            case ImageFormat::BC6H_SFLOAT_BLOCK:                    return Vec2(4, 4);
            case ImageFormat::BC7_UNORM_BLOCK:                      return Vec2(4, 4);
            case ImageFormat::BC7_SRGB_BLOCK:                       return Vec2(4, 4);

            case ImageFormat::ETC2_R8G8B8_UNORM_BLOCK:              return Vec2(4, 4);
            case ImageFormat::ETC2_R8G8B8_SRGB_BLOCK:               return Vec2(4, 4);
            case ImageFormat::ETC2_R8G8B8A1_UNORM_BLOCK:            return Vec2(4, 4);
            case ImageFormat::ETC2_R8G8B8A1_SRGB_BLOCK:             return Vec2(4, 4);
            case ImageFormat::ETC2_R8G8B8A8_UNORM_BLOCK:            return Vec2(4, 4);
            case ImageFormat::ETC2_R8G8B8A8_SRGB_BLOCK:             return Vec2(4, 4);

            case ImageFormat::EAC_R11_UNORM_BLOCK:                  return Vec2(4, 4);
            case ImageFormat::EAC_R11_SNORM_BLOCK:                  return Vec2(4, 4);
            case ImageFormat::EAC_R11G11_UNORM_BLOCK:               return Vec2(4, 4);
            case ImageFormat::EAC_R11G11_SNORM_BLOCK:               return Vec2(4, 4);

            case ImageFormat::ASTC_4x4_UNORM_BLOCK:                 return Vec2(4, 4);
            case ImageFormat::ASTC_4x4_SRGB_BLOCK:                  return Vec2(4, 4);
            case ImageFormat::ASTC_5x4_UNORM_BLOCK:                 return Vec2(5, 4);
            case ImageFormat::ASTC_5x4_SRGB_BLOCK:                  return Vec2(5, 4);
            case ImageFormat::ASTC_5x5_UNORM_BLOCK:                 return Vec2(5, 4);
            case ImageFormat::ASTC_5x5_SRGB_BLOCK:                  return Vec2(5, 4);
            case ImageFormat::ASTC_6x5_UNORM_BLOCK:                 return Vec2(6, 5);
            case ImageFormat::ASTC_6x5_SRGB_BLOCK:                  return Vec2(6, 5);
            case ImageFormat::ASTC_6x6_UNORM_BLOCK:                 return Vec2(6, 6);
            case ImageFormat::ASTC_6x6_SRGB_BLOCK:                  return Vec2(6, 6);
            case ImageFormat::ASTC_8x5_UNORM_BLOCK:                 return Vec2(8, 5);
            case ImageFormat::ASTC_8x5_SRGB_BLOCK:                  return Vec2(8, 5);
            case ImageFormat::ASTC_8x6_UNORM_BLOCK:                 return Vec2(8, 6);
            case ImageFormat::ASTC_8x6_SRGB_BLOCK:                  return Vec2(8, 6);
            case ImageFormat::ASTC_8x8_UNORM_BLOCK:                 return Vec2(8, 8);
            case ImageFormat::ASTC_8x8_SRGB_BLOCK:                  return Vec2(8, 8);
            case ImageFormat::ASTC_10x5_UNORM_BLOCK:                return Vec2(10, 5);
            case ImageFormat::ASTC_10x5_SRGB_BLOCK:                 return Vec2(10, 5);
            case ImageFormat::ASTC_10x6_UNORM_BLOCK:                return Vec2(10, 6);
            case ImageFormat::ASTC_10x6_SRGB_BLOCK:                 return Vec2(10, 6);
            case ImageFormat::ASTC_10x8_UNORM_BLOCK:                return Vec2(10, 8);
            case ImageFormat::ASTC_10x8_SRGB_BLOCK:                 return Vec2(10, 8);
            case ImageFormat::ASTC_10x10_UNORM_BLOCK:               return Vec2(10, 10);
            case ImageFormat::ASTC_10x10_SRGB_BLOCK:                return Vec2(10, 10);
            case ImageFormat::ASTC_12x10_UNORM_BLOCK:               return Vec2(12, 10);
            case ImageFormat::ASTC_12x10_SRGB_BLOCK:                return Vec2(12, 10);
            case ImageFormat::ASTC_12x12_UNORM_BLOCK:               return Vec2(12, 12);
            case ImageFormat::ASTC_12x12_SRGB_BLOCK:                return Vec2(12, 12);

            case ImageFormat::ASTC_4x4_SFLOAT_BLOCK:                return Vec2(4, 4);
            case ImageFormat::ASTC_5x4_SFLOAT_BLOCK:                return Vec2(5, 4);
            case ImageFormat::ASTC_5x5_SFLOAT_BLOCK:                return Vec2(5, 5);
            case ImageFormat::ASTC_6x5_SFLOAT_BLOCK:                return Vec2(6, 5);
            case ImageFormat::ASTC_6x6_SFLOAT_BLOCK:                return Vec2(6, 6);
            case ImageFormat::ASTC_8x5_SFLOAT_BLOCK:                return Vec2(8, 5);
            case ImageFormat::ASTC_8x6_SFLOAT_BLOCK:                return Vec2(8, 6);
            case ImageFormat::ASTC_8x8_SFLOAT_BLOCK:                return Vec2(8, 8);
            case ImageFormat::ASTC_10x5_SFLOAT_BLOCK:               return Vec2(10, 5);
            case ImageFormat::ASTC_10x6_SFLOAT_BLOCK:               return Vec2(10, 6);
            case ImageFormat::ASTC_10x8_SFLOAT_BLOCK:               return Vec2(10, 8);
            case ImageFormat::ASTC_10x10_SFLOAT_BLOCK:              return Vec2(10, 10);
            case ImageFormat::ASTC_12x10_SFLOAT_BLOCK:              return Vec2(12, 10);
            case ImageFormat::ASTC_12x12_SFLOAT_BLOCK:              return Vec2(12, 12);
            case ImageFormat::PVRTC1_2BPP_SRGB_BLOCK_IMG:           return Vec2(8, 4);
            case ImageFormat::PVRTC1_4BPP_SRGB_BLOCK_IMG:           return Vec2(4, 4);
            case ImageFormat::PVRTC1_2BPP_UNORM_BLOCK_IMG:          return Vec2(8, 4);
            case ImageFormat::PVRTC1_4BPP_UNORM_BLOCK_IMG:          return Vec2(4, 4);
            case ImageFormat::PVRTC2_2BPP_SRGB_BLOCK_IMG:           return Vec2(8, 4);
            case ImageFormat::PVRTC2_4BPP_SRGB_BLOCK_IMG:           return Vec2(4, 4);
            case ImageFormat::PVRTC2_2BPP_UNORM_BLOCK_IMG:          return Vec2(8, 4);
            case ImageFormat::PVRTC2_4BPP_UNORM_BLOCK_IMG:          return Vec2(4, 4);

            default:
                AE_ERROR("Unsupported texture format given!")
                return Vec2(0, 0);
        }
	}


    bool IsFloatingPointFormat(ImageFormat imageFormat)
    {
        switch (imageFormat)
        {
            case ImageFormat::R16_SFLOAT:
            case ImageFormat::R16G16_SFLOAT:
            case ImageFormat::R16G16B16_SFLOAT:
            case ImageFormat::R16G16B16A16_SFLOAT:

            case ImageFormat::R32_SFLOAT:
            case ImageFormat::R32G32_SFLOAT:
            case ImageFormat::R32G32B32_SFLOAT:
            case ImageFormat::R32G32B32A32_SFLOAT:

            case ImageFormat::R64_SFLOAT:
            case ImageFormat::R64G64_SFLOAT:
            case ImageFormat::R64G64B64_SFLOAT:
            case ImageFormat::R64G64B64A64_SFLOAT:

            case ImageFormat::B10G11R11_UFLOAT_PACK32:
            case ImageFormat::E5B9G9R9_UFLOAT_PACK32:
            case ImageFormat::D32_SFLOAT:
            case ImageFormat::D32_SFLOAT_S8_UINT:

            case ImageFormat::BC6H_UFLOAT_BLOCK:
            case ImageFormat::BC6H_SFLOAT_BLOCK:

            case ImageFormat::ASTC_4x4_SFLOAT_BLOCK:
            case ImageFormat::ASTC_5x4_SFLOAT_BLOCK:
            case ImageFormat::ASTC_5x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_6x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_6x6_SFLOAT_BLOCK:
            case ImageFormat::ASTC_8x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_8x6_SFLOAT_BLOCK:
            case ImageFormat::ASTC_8x8_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x5_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x6_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x8_SFLOAT_BLOCK:
            case ImageFormat::ASTC_10x10_SFLOAT_BLOCK:
            case ImageFormat::ASTC_12x10_SFLOAT_BLOCK:
            case ImageFormat::ASTC_12x12_SFLOAT_BLOCK:
                return true;

            default:
                return false;
        }
    }


    bool IsIntegerFormat(ImageFormat imageFormat)
    {
        switch (imageFormat)
        {
            case ImageFormat::R4G4_UNORM_PACK8:

            case ImageFormat::R4G4B4A4_UNORM_PACK16:
            case ImageFormat::B4G4R4A4_UNORM_PACK16:
            case ImageFormat::R5G6B5_UNORM_PACK16:
            case ImageFormat::B5G6R5_UNORM_PACK16:
            case ImageFormat::R5G5B5A1_UNORM_PACK16:
            case ImageFormat::B5G5R5A1_UNORM_PACK16:
            case ImageFormat::A1R5G5B5_UNORM_PACK16:

            case ImageFormat::R8_UNORM:
            case ImageFormat::R8_SNORM:
            case ImageFormat::R8_USCALED:
            case ImageFormat::R8_SSCALED:
            case ImageFormat::R8_UINT:
            case ImageFormat::R8_SINT:
            case ImageFormat::R8_SRGB:

            case ImageFormat::R8G8_UNORM:
            case ImageFormat::R8G8_SNORM:
            case ImageFormat::R8G8_USCALED:
            case ImageFormat::R8G8_SSCALED:
            case ImageFormat::R8G8_UINT:
            case ImageFormat::R8G8_SINT:
            case ImageFormat::R8G8_SRGB:

            case ImageFormat::R8G8B8_UNORM:
            case ImageFormat::R8G8B8_SNORM:
            case ImageFormat::R8G8B8_USCALED:
            case ImageFormat::R8G8B8_SSCALED:
            case ImageFormat::R8G8B8_UINT:
            case ImageFormat::R8G8B8_SINT:
            case ImageFormat::R8G8B8_SRGB:

            case ImageFormat::B8G8R8_UNORM:
            case ImageFormat::B8G8R8_SNORM:
            case ImageFormat::B8G8R8_USCALED:
            case ImageFormat::B8G8R8_SSCALED:
            case ImageFormat::B8G8R8_UINT:
            case ImageFormat::B8G8R8_SINT:
            case ImageFormat::B8G8R8_SRGB:

            case ImageFormat::R8G8B8A8_UNORM:
            case ImageFormat::R8G8B8A8_SNORM:
            case ImageFormat::R8G8B8A8_USCALED:
            case ImageFormat::R8G8B8A8_SSCALED:
            case ImageFormat::R8G8B8A8_UINT:
            case ImageFormat::R8G8B8A8_SINT:
            case ImageFormat::R8G8B8A8_SRGB:

            case ImageFormat::B8G8R8A8_UNORM:
            case ImageFormat::B8G8R8A8_SNORM:
            case ImageFormat::B8G8R8A8_USCALED:
            case ImageFormat::B8G8R8A8_SSCALED:
            case ImageFormat::B8G8R8A8_UINT:
            case ImageFormat::B8G8R8A8_SINT:
            case ImageFormat::B8G8R8A8_SRGB:

            case ImageFormat::A8B8G8R8_UNORM_PACK32:
            case ImageFormat::A8B8G8R8_SNORM_PACK32:
            case ImageFormat::A8B8G8R8_USCALED_PACK32:
            case ImageFormat::A8B8G8R8_SSCALED_PACK32:
            case ImageFormat::A8B8G8R8_UINT_PACK32:
            case ImageFormat::A8B8G8R8_SINT_PACK32:
            case ImageFormat::A8B8G8R8_SRGB_PACK32:

            case ImageFormat::A2R10G10B10_UNORM_PACK32:
            case ImageFormat::A2R10G10B10_SNORM_PACK32:
            case ImageFormat::A2R10G10B10_USCALED_PACK32:
            case ImageFormat::A2R10G10B10_SSCALED_PACK32:
            case ImageFormat::A2R10G10B10_UINT_PACK32:
            case ImageFormat::A2R10G10B10_SINT_PACK32:
            case ImageFormat::A2B10G10R10_UNORM_PACK32:
            case ImageFormat::A2B10G10R10_SNORM_PACK32:
            case ImageFormat::A2B10G10R10_USCALED_PACK32:
            case ImageFormat::A2B10G10R10_SSCALED_PACK32:
            case ImageFormat::A2B10G10R10_UINT_PACK32:
            case ImageFormat::A2B10G10R10_SINT_PACK32:

            case ImageFormat::R16_UNORM:
            case ImageFormat::R16_SNORM:
            case ImageFormat::R16_USCALED:
            case ImageFormat::R16_SSCALED:
            case ImageFormat::R16_UINT:
            case ImageFormat::R16_SINT:

            case ImageFormat::R16G16_UNORM:
            case ImageFormat::R16G16_SNORM:
            case ImageFormat::R16G16_USCALED:
            case ImageFormat::R16G16_SSCALED:
            case ImageFormat::R16G16_UINT:
            case ImageFormat::R16G16_SINT:

            case ImageFormat::R16G16B16_UNORM:
            case ImageFormat::R16G16B16_SNORM:
            case ImageFormat::R16G16B16_USCALED:
            case ImageFormat::R16G16B16_SSCALED:
            case ImageFormat::R16G16B16_UINT:
            case ImageFormat::R16G16B16_SINT:

            case ImageFormat::R16G16B16A16_UNORM:
            case ImageFormat::R16G16B16A16_SNORM:
            case ImageFormat::R16G16B16A16_USCALED:
            case ImageFormat::R16G16B16A16_SSCALED:
            case ImageFormat::R16G16B16A16_UINT:
            case ImageFormat::R16G16B16A16_SINT:

            case ImageFormat::R32_UINT:
            case ImageFormat::R32_SINT:

            case ImageFormat::R32G32_UINT:
            case ImageFormat::R32G32_SINT:

            case ImageFormat::R32G32B32_UINT:
            case ImageFormat::R32G32B32_SINT:

            case ImageFormat::R32G32B32A32_UINT:
            case ImageFormat::R32G32B32A32_SINT:

            case ImageFormat::R64_UINT:
            case ImageFormat::R64_SINT:

            case ImageFormat::R64G64_UINT:
            case ImageFormat::R64G64_SINT:

            case ImageFormat::R64G64B64_UINT:
            case ImageFormat::R64G64B64_SINT:

            case ImageFormat::R64G64B64A64_UINT:
            case ImageFormat::R64G64B64A64_SINT:

            case ImageFormat::D16_UNORM:
            case ImageFormat::X8_D24_UNORM_PACK32:

            case ImageFormat::S8_UINT:
            case ImageFormat::D16_UNORM_S8_UINT:
            case ImageFormat::D24_UNORM_S8_UINT:

            case ImageFormat::BC1_RGB_UNORM_BLOCK:
            case ImageFormat::BC1_RGB_SRGB_BLOCK:
            case ImageFormat::BC1_RGBA_UNORM_BLOCK:
            case ImageFormat::BC1_RGBA_SRGB_BLOCK:
            case ImageFormat::BC2_UNORM_BLOCK:
            case ImageFormat::BC2_SRGB_BLOCK:
            case ImageFormat::BC3_UNORM_BLOCK:
            case ImageFormat::BC3_SRGB_BLOCK:
            case ImageFormat::BC4_UNORM_BLOCK:
            case ImageFormat::BC4_SNORM_BLOCK:
            case ImageFormat::BC5_UNORM_BLOCK:
            case ImageFormat::BC5_SNORM_BLOCK:
            case ImageFormat::BC7_UNORM_BLOCK:
            case ImageFormat::BC7_SRGB_BLOCK:

            case ImageFormat::ETC2_R8G8B8_UNORM_BLOCK:
            case ImageFormat::ETC2_R8G8B8_SRGB_BLOCK:
            case ImageFormat::ETC2_R8G8B8A1_UNORM_BLOCK:
            case ImageFormat::ETC2_R8G8B8A1_SRGB_BLOCK:
            case ImageFormat::ETC2_R8G8B8A8_UNORM_BLOCK:
            case ImageFormat::ETC2_R8G8B8A8_SRGB_BLOCK:

            case ImageFormat::EAC_R11_UNORM_BLOCK:
            case ImageFormat::EAC_R11_SNORM_BLOCK:
            case ImageFormat::EAC_R11G11_UNORM_BLOCK:
            case ImageFormat::EAC_R11G11_SNORM_BLOCK:

            case ImageFormat::ASTC_4x4_UNORM_BLOCK:
            case ImageFormat::ASTC_4x4_SRGB_BLOCK:
            case ImageFormat::ASTC_5x4_UNORM_BLOCK:
            case ImageFormat::ASTC_5x4_SRGB_BLOCK:
            case ImageFormat::ASTC_5x5_UNORM_BLOCK:
            case ImageFormat::ASTC_5x5_SRGB_BLOCK:
            case ImageFormat::ASTC_6x5_UNORM_BLOCK:
            case ImageFormat::ASTC_6x5_SRGB_BLOCK:
            case ImageFormat::ASTC_6x6_UNORM_BLOCK:
            case ImageFormat::ASTC_6x6_SRGB_BLOCK:
            case ImageFormat::ASTC_8x5_UNORM_BLOCK:
            case ImageFormat::ASTC_8x5_SRGB_BLOCK:
            case ImageFormat::ASTC_8x6_UNORM_BLOCK:
            case ImageFormat::ASTC_8x6_SRGB_BLOCK:
            case ImageFormat::ASTC_8x8_UNORM_BLOCK:
            case ImageFormat::ASTC_8x8_SRGB_BLOCK:
            case ImageFormat::ASTC_10x5_UNORM_BLOCK:
            case ImageFormat::ASTC_10x5_SRGB_BLOCK:
            case ImageFormat::ASTC_10x6_UNORM_BLOCK:
            case ImageFormat::ASTC_10x6_SRGB_BLOCK:
            case ImageFormat::ASTC_10x8_UNORM_BLOCK:
            case ImageFormat::ASTC_10x8_SRGB_BLOCK:
            case ImageFormat::ASTC_10x10_UNORM_BLOCK:
            case ImageFormat::ASTC_10x10_SRGB_BLOCK:
            case ImageFormat::ASTC_12x10_UNORM_BLOCK:
            case ImageFormat::ASTC_12x10_SRGB_BLOCK:
            case ImageFormat::ASTC_12x12_UNORM_BLOCK:
            case ImageFormat::ASTC_12x12_SRGB_BLOCK:

            case ImageFormat::A4R4G4B4_UNORM_PACK16:
            case ImageFormat::A4B4G4R4_UNORM_PACK16:
            case ImageFormat::A1B5G5R5_UNORM_PACK16:
            case ImageFormat::PVRTC1_2BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC1_4BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC1_2BPP_UNORM_BLOCK_IMG:
            case ImageFormat::PVRTC1_4BPP_UNORM_BLOCK_IMG:
            case ImageFormat::PVRTC2_2BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC2_4BPP_SRGB_BLOCK_IMG:
            case ImageFormat::PVRTC2_2BPP_UNORM_BLOCK_IMG:
            case ImageFormat::PVRTC2_4BPP_UNORM_BLOCK_IMG:
                return true;

            default:
                return false;
        }
    }


    bool IsDepthFormat(ImageFormat imageFormat)
    {
        switch (imageFormat)
        {
            case ImageFormat::D16_UNORM:
            case ImageFormat::X8_D24_UNORM_PACK32:
            case ImageFormat::D32_SFLOAT:

            case ImageFormat::D16_UNORM_S8_UINT:
            case ImageFormat::D24_UNORM_S8_UINT:
            case ImageFormat::D32_SFLOAT_S8_UINT:
                return true;

            default:
                return false;
        }
    }


    bool IsStencilFormat(ImageFormat imageFormat)
    {
        switch (imageFormat)
        {
            case ImageFormat::S8_UINT:
            case ImageFormat::D16_UNORM_S8_UINT:
            case ImageFormat::D24_UNORM_S8_UINT:
            case ImageFormat::D32_SFLOAT_S8_UINT:
                return true;

            default:
                return false;
        }
    }

}
