#pragma once

#include "Camera.h"
#include "Color.h"
#include "Math.h"
#include "TextureHandle.h"

// raylib.h includes this in place of its own types, so the engine and raylib pass the same ones around. Only raylib's
// header may include it. See libs/vendor/CHANGES.md.
using engine::Camera2D;
using engine::Camera3D;
using engine::Color;
using engine::Matrix;
using engine::Quaternion;
using engine::Rectangle;
using engine::Vector2;
using engine::Vector3;
using engine::Vector4;
using Camera = engine::Camera3D;
using Texture = engine::TextureHandle;
using Texture2D = engine::TextureHandle;
using TextureCubemap = engine::TextureHandle;
using RenderTexture = engine::TargetHandle;
using RenderTexture2D = engine::TargetHandle;
using namespace engine::colors;
