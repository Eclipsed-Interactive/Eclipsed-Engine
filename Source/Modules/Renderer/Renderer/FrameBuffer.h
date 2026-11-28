#pragma once

namespace Eclipse::Graphics
{
	enum Eclipsed_FrameBufferFiltering
	{
		Eclipsed_FrameBufferFiltering_POINT = 0x2600, // GL_NEAREST
		Eclipsed_FrameBufferFiltering_BILINEAR = 0x2601, // GL_LINEAR
	};

	enum Eclipsed_FrameBufferColorType
	{
		Eclipsed_FrameBufferColorType_RGB = 0x1907, // GL_RGB
		Eclipsed_FrameBufferColorType_RGB16F = 0x881B, // GL_RGB16F
		Eclipsed_FrameBufferColorType_R32I = 0x8235, // GL_R32I
	};

	enum Eclipsed_FrameBufferColor
	{
		Eclipsed_FrameBufferColor_RGB = 0x1907, // GL_RGB
		Eclipsed_FrameBufferColor_RGBA = 0x1908, // GL_RGBA
		Eclipsed_FrameBufferColor_RED_INTEGER = 0x8D94, // GL_RED_INTEGER
	};

	enum Eclipsed_FrameBufferType
	{
		Eclipsed_FrameBufferType_FLOAT = 0x1907, // GL_FLOAT
		Eclipsed_FrameBufferType_UNSIGNED_BYTE = 0x1401, // GL_UNSIGNED_BYTE
		Eclipsed_FrameBufferType_INT = 0x1404, // GL_INT
	};

	struct FrameBuffer
	{
		unsigned frameBufferIndex = 0;
		unsigned textureIndex = 0;
	};
}