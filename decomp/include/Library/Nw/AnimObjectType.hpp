#pragma once

#include "Types.hpp"

enum AnimObjectType
{
    cAnimObjectType_Bone = 0,
    cAnimObjectType_MaterialColor = 1,
    cAnimObjectType_TextureSampler = 2,
    cAnimObjectType_TextureMapper = 3,
    cAnimObjectType_BlendOperation = 4,
    cAnimObjectType_TextureCoordinator = 5,
    cAnimObjectType_Model = 6,
    cAnimObjectType_Mesh = 7,
    cAnimObjectType_MeshNodeVisibility = 8,
    cAnimObjectType_TransformNode = 9,
    cAnimObjectType_CameraViewUpdater = 10,
    cAnimObjectType_CameraProjectionUpdater = 11,
    cAnimObjectType_Light = 12,
    cAnimObjectType_FragmentLight = 13,
    cAnimObjectType_VertexLight = 14,
    cAnimObjectType_HemiSphereLight = 15,
    cAnimObjectType_AmbientLight = 16,
    cAnimObjectType_Fog = 17,
};
