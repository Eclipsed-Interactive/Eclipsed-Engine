#include "OpenGL_GraphicsDevice.h"

#include "OpenGL/glad/glad.h"

#include <filesystem>
#include <Core/PathManager.h>
#include <fstream>
#include <stdexcept>
#include <string>

#include "Renderer/ParticleCommon.h"

namespace Eclipse::Graphics::OpenGL
{
	void OpenGL_GraphicsDevice::SetBlendMode(BlendMode mode)
	{
		switch (mode)
		{
		case Eclipse::Graphics::BlendMode::Alpha:	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); break;
		case Eclipse::Graphics::BlendMode::Additive:glBlendFunc(GL_ONE, GL_ONE); break;
		case Eclipse::Graphics::BlendMode::Multiply:glBlendFunc(GL_DST_COLOR, GL_ZERO); break;
		case Eclipse::Graphics::BlendMode::Screen:	glBlendFunc(GL_ONE_MINUS_DST_COLOR, GL_ONE); break;
		}
	}

	unsigned int OpenGL_GraphicsDevice::CreateTexture(const std::span<const Byte> somePixels, TextureDescription& aTextureDescription)
	{
		unsigned int id = 0;
		glGenTextures(1, &id);
		glBindTexture(GL_TEXTURE_2D, id);

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

		GLenum format = GL_RGB;

		switch (aTextureDescription.channels)
		{
		case 1: format = GL_RED;  break;
		case 2: format = GL_RG;   break;
		case 3: format = GL_RGB;  break;
		case 4: format = GL_RGBA; break;

		default:
			throw std::runtime_error("Unsupported channel count.");
		}

		glTexImage2D(GL_TEXTURE_2D, 0, format, aTextureDescription.width, aTextureDescription.height, 0, format, GL_UNSIGNED_BYTE, somePixels.data());
		glGenerateMipmap(GL_TEXTURE_2D);

		glBindTexture(GL_TEXTURE_2D, 0);

		return id;
	}

	unsigned int OpenGL_GraphicsDevice::CreateShader(const std::span<const Eclipse::Byte> someSpirvs, ShaderStage aStage)
	{
		GLenum glType = 0;
		switch (aStage)
		{
		case ShaderStage::Vertex:   glType = GL_VERTEX_SHADER;   break;
		case ShaderStage::Pixel:    glType = GL_FRAGMENT_SHADER; break;
		case ShaderStage::Geometry: glType = GL_GEOMETRY_SHADER; break;
		case ShaderStage::Compute:  glType = GL_COMPUTE_SHADER;  break;
		}

		unsigned int id = glCreateShader(glType);
		glShaderBinary(1, &id, GL_SHADER_BINARY_FORMAT_SPIR_V, someSpirvs.data(), (int)someSpirvs.size());
		if (GLenum err = glGetError(); err != GL_NO_ERROR)
			printf("glShaderBinary failed: 0x%x\n", err);  // e.g. GL_INVALID_VALUE for a bad blob or size

		glSpecializeShader(id, "main", 0, nullptr, nullptr);

		GLint ok = GL_FALSE;
		glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
		if (!ok) {
			GLint len = 0;
			glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
			std::string log(len > 0 ? len : 1, '\0');
			glGetShaderInfoLog(id, len, nullptr, log.data());
			printf("Shader specialization failed:\n%s\n", log.c_str());
		}

		return id;
	}

	unsigned int OpenGL_GraphicsDevice::CreateShaderProgram(unsigned int* ps, unsigned int* vs)
	{
		unsigned int program = glCreateProgram();

		if(vs) glAttachShader(program, *vs);
		if(ps) glAttachShader(program, *ps);
		glLinkProgram(program);

		GLint linked = GL_FALSE;
		glGetProgramiv(program, GL_LINK_STATUS, &linked);
		if (!linked) {
			GLint len = 0;
			glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
			std::string log(len > 0 ? len : 1, '\0');
			glGetProgramInfoLog(program, len, nullptr, log.data());

			throw;
		}

		if (vs) glDetachShader(program, *vs);
		if (ps) glDetachShader(program, *ps);

		return program;
	}

	void OpenGL_GraphicsDevice::DeleteTexture(unsigned int id)
	{
		glDeleteTextures(1, &id);
	}

	void OpenGL_GraphicsDevice::Clear(ClearFlags flags, const Math::Color& color, float depth, unsigned char stencil)
	{
		GLbitfield mask = 0;

		if ((flags & ClearFlags::Color) != ClearFlags::None)
		{
			glClearColor(color.r, color.g, color.b, color.a);
			mask |= GL_COLOR_BUFFER_BIT;
		}

		if ((flags & ClearFlags::Depth) != ClearFlags::None)
		{
			glClearDepth(depth);
			mask |= GL_DEPTH_BUFFER_BIT;
		}

		if ((flags & ClearFlags::Stencil) != ClearFlags::None)
		{
			glClearStencil(stencil);
			mask |= GL_STENCIL_BUFFER_BIT;
		}

		glClear(mask);
	}

	void OpenGL_GraphicsDevice::ClearIntegerFrameBuffer()
	{
		GLint ZeroClearColor[] = {0, 0, 0, 0};
		glClearBufferiv(GL_COLOR, 0, ZeroClearColor);
	}

	void OpenGL_GraphicsDevice::BindFrameBuffer(unsigned aFrameBuffer)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, aFrameBuffer);
	}

	FrameBuffer OpenGL_GraphicsDevice::CreateFrameBuffer(Eclipsed_FrameBufferFiltering aBufferFiltering, Eclipsed_FrameBufferColorType aBufferColorType, Eclipsed_FrameBufferColor aBufferColor, Eclipsed_FrameBufferType aBufferType)
	{
		FrameBuffer buf;

		glGenTextures(1, &buf.textureIndex);
		glBindTexture(GL_TEXTURE_2D, buf.textureIndex);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, aBufferFiltering);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, aBufferFiltering);

		glTexImage2D(GL_TEXTURE_2D, 0, aBufferColorType, 1920, 1080, 0, aBufferColor, aBufferType, NULL);

		glGenFramebuffers(1, &buf.frameBufferIndex);
		glBindFramebuffer(GL_FRAMEBUFFER, buf.frameBufferIndex);

		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, buf.textureIndex, 0);

		return buf;
	}

	void OpenGL_GraphicsDevice::SetViewport(const Math::Vector2ui& size, const Math::Vector2ui& pos)
	{
		glViewport(pos.x, pos.y, size.x, size.y);
	}

	void OpenGL_GraphicsDevice::ChangeImageDimensions(Math::Vector2f size, Eclipsed_FrameBufferColorType aBufferColorType, Eclipsed_FrameBufferColor aBufferColor, Eclipsed_FrameBufferType aBufferType)
	{
		glTexImage2D(GL_TEXTURE_2D, 0, aBufferColorType, size.x, size.y, 0, aBufferColor, aBufferType, NULL);

		//glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size.x, size.y, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
	}

	void OpenGL_GraphicsDevice::ReadPixelOnFrameBuffer(const Math::Vector2ui& Position, Math::Vector4ub* Color)
	{
		glReadBuffer(GL_COLOR_ATTACHMENT0);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glReadPixels(Position.x, Position.y, 1, 1, GL_RGBA, GL_UNSIGNED_BYTE, &Color);
	}

	void OpenGL_GraphicsDevice::ReadPixelOnFrameBuffer(const Math::Vector2ui& Position, int* Color)
	{
		glReadBuffer(GL_COLOR_ATTACHMENT0);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

		glReadPixels(Position.x, Position.y, 1, 1, GL_RED_INTEGER, GL_INT, Color);

		GLenum status = glCheckFramebufferStatus(GL_READ_FRAMEBUFFER);
		if (status != GL_FRAMEBUFFER_COMPLETE) {
			const char* s = "unknown";
			switch (status) {
			case GL_FRAMEBUFFER_UNDEFINED:                     
				s = "UNDEFINED (framebuffer 0 has no window surface)"; break;
			case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:         
				s = "INCOMPLETE_ATTACHMENT"; break;
			case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT: 
				s = "MISSING_ATTACHMENT (nothing attached)"; break;
			case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:        
				s = "INCOMPLETE_DRAW_BUFFER"; break;
			case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:        
				s = "INCOMPLETE_READ_BUFFER"; break;
			case GL_FRAMEBUFFER_UNSUPPORTED:                   
				s = "UNSUPPORTED (format combination)"; break;
			case GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE:        
				s = "INCOMPLETE_MULTISAMPLE (sample counts differ)"; break;
			}
			printf("Read FBO incomplete: %s (0x%x)\n", s, status);
		}
	}

	Sprite* OpenGL_GraphicsDevice::CreateSprite()
	{
		Sprite* sprite = new Sprite;

		glGenVertexArrays(1, &sprite->GetSpriteBufferID());
		glBindVertexArray(sprite->GetSpriteBufferID());

		glGenBuffers(1, &sprite->GetVertexBufferID());
		glGenBuffers(1, &sprite->GetIndexBufferID());

		glBindBuffer(GL_ARRAY_BUFFER, sprite->GetVertexBufferID());
		glBufferData(GL_ARRAY_BUFFER, sizeof(sprite->Verticies), sprite->Verticies, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sprite->GetIndexBufferID());
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sprite->Indices), sprite->Indices, GL_STATIC_DRAW);

		{
			// glVertexAttribPointer(shader layout index, total number of floats/ints/bools etc, GL_[your type], GL_FALSE, vertex stride, offset from last layout position start)
			// Matrix4x4 would be index 0, 1, 2 and 3 set as in setting 4 float4's

			glEnableVertexAttribArray(0);
			glEnableVertexAttribArray(1);

			glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Sprite::Vertex), (void*)offsetof(Sprite::Vertex, posX));
			glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Sprite::Vertex), (void*)offsetof(Sprite::Vertex, texCoordX));
		}
		{
			glGenBuffers(1, &sprite->GetInstanceVBOID());
			glBindBuffer(GL_ARRAY_BUFFER, sprite->GetInstanceVBOID());
			Sprite::InstanceTransform transform;
			glBufferData(GL_ARRAY_BUFFER, sizeof(Sprite::InstanceTransform), &transform, GL_DYNAMIC_DRAW);

			const GLsizei stride = sizeof(Sprite::InstanceTransform);

			//Instancing
			glEnableVertexAttribArray(2);
			glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Sprite::InstanceTransform, Position));
			glEnableVertexAttribArray(3);
			glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Sprite::InstanceTransform, Scale));
			glEnableVertexAttribArray(4);
			glVertexAttribPointer(4, 1, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Sprite::InstanceTransform, Rotation));

#ifdef ECL_EDITOR
			glEnableVertexAttribArray(5);
			glVertexAttribIPointer(5, 1, GL_INT,			stride, (void*)offsetof(Sprite::InstanceTransform, PixelPickColor));
#endif // ECL_EDITOR

			glVertexAttribDivisor(2, 1);
			glVertexAttribDivisor(3, 1);
			glVertexAttribDivisor(4, 1);

#ifdef ECL_EDITOR
			glVertexAttribDivisor(5, 1);
#endif // ECL_EDITOR

			glBindBuffer(GL_ARRAY_BUFFER, 0);
		}

		glBindVertexArray(0);

		return sprite;
	}

	TextSprite* OpenGL_GraphicsDevice::CreateTextSprite()
	{
		TextSprite* sprite = new TextSprite;
		glGenVertexArrays(1, &sprite->GetSpriteBufferID());
		glBindVertexArray(sprite->GetSpriteBufferID());

		glGenBuffers(1, &sprite->GetVertexBufferID());
		glGenBuffers(1, &sprite->GetIndexBufferID());

		glBindBuffer(GL_ARRAY_BUFFER, sprite->GetVertexBufferID());
		glBufferData(GL_ARRAY_BUFFER, sizeof(sprite->Vertices), sprite->Vertices, GL_STATIC_DRAW);

		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sprite->GetIndexBufferID());
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sprite->Indices), sprite->Indices, GL_STATIC_DRAW);

		{
			// glVertexAttribPointer(shader layout index, total number of floats/ints/bools etc, GL_[your type], GL_FALSE, vertex stride, offset from last layout position start)
			// Matrix4x4 would be index 0, 1, 2 and 3 set as in setting 4 float4's

			size_t offset = 0;
			// Position
			glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(TextSprite::Vertex), (void*)offset);
			offset += 2 * sizeof(float);

			// TexCoord
			glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(TextSprite::Vertex), (void*)offset);
			offset += 2 * sizeof(float);

			glEnableVertexAttribArray(1);
			glEnableVertexAttribArray(0);
		}

		glBindVertexArray(0);

		return sprite;
	}


	void CheckShader(GLuint id, const char* name)
	{
		GLint ok = GL_FALSE;
		glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
		if (!ok)
		{
			GLint len = 0;
			glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
			std::string log(len > 1 ? len : 1, '\0');
			glGetShaderInfoLog(id, len, NULL, log.data());
			fprintf(stderr, "%s shader compile failed:\n%s\n", name, log.c_str());

			throw std::runtime_error(std::string(name) + " shader compile failed:\n" + log);
		}
	};

	void CheckProgram(GLuint id)
	{
		GLint linked = GL_FALSE;
		glGetProgramiv(id, GL_LINK_STATUS, &linked);
		if (!linked)
		{
			GLint len = 0;
			glGetProgramiv(id, GL_INFO_LOG_LENGTH, &len);
			std::string log(len > 1 ? len : 1, '\0');
			glGetProgramInfoLog(id, len, NULL, log.data());
			fprintf(stderr, "Program link failed:\n%s\n", log.c_str());
			throw std::runtime_error("Program link failed:\n" + log);
		}
	};

	ParticleDrawer* OpenGL_GraphicsDevice::CreateParticleDrawer()
	{
		ParticleDrawer* particleDrawer = new ParticleDrawer;

		CreateParticleShaderStorageBufferObject(particleDrawer->GetParticleDataSSBOID(), particleDrawer->GetFreeListSSBOID());

		glGenVertexArrays(1, &particleDrawer->GetBufferID());
		glBindVertexArray(particleDrawer->GetBufferID());

		glBindBuffer(GL_ARRAY_BUFFER, particleDrawer->GetParticleDataSSBOID());

		{
			const GLsizei stride = sizeof(Particles::ParticleData);

			glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Particles::ParticleData, Position));
			glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Particles::ParticleData, Velocity));
			glVertexAttribIPointer(2, 4, GL_INT, stride, (void*)offsetof(Particles::ParticleData, Color));
			glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Particles::ParticleData, Gravity));
			glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Particles::ParticleData, pad0));
			glVertexAttribPointer(5, 4, GL_FLOAT, GL_FALSE, stride, (void*)offsetof(Particles::ParticleData, MaxLife));

			glEnableVertexAttribArray(0);
			glEnableVertexAttribArray(1);
			glEnableVertexAttribArray(2);
			glEnableVertexAttribArray(3);
			glEnableVertexAttribArray(4);
			glEnableVertexAttribArray(5);
		}

		unsigned& VtxShaderID = particleDrawer->GetVTXShaderID();
		unsigned& GeoShaderID = particleDrawer->GetGeometryShaderID();
		unsigned& PxShaderID = particleDrawer->GetPixelShaderID();
		unsigned& ProgramID = particleDrawer->GetProgramID();


		VtxShaderID = glCreateShader(GL_VERTEX_SHADER);
		{
			std::filesystem::path AssetPath = PathManager::GetEngineAssetsPath() / "Default/Shaders/Particles/ParticleShader.vglsl";
			std::fstream inputStream(AssetPath, std::ios::in);

			size_t size = std::filesystem::file_size(AssetPath);
			std::string ComputeShaderSource;
			ComputeShaderSource.resize(size);

			inputStream.read(ComputeShaderSource.data(), size);
			const char* src = ComputeShaderSource.c_str();
			glShaderSource(VtxShaderID, 1, &src, NULL);
		}
		glCompileShader(VtxShaderID);
		CheckShader(VtxShaderID, "Vertex");


		GeoShaderID = glCreateShader(GL_GEOMETRY_SHADER);
		{
			std::filesystem::path AssetPath = PathManager::GetEngineAssetsPath() / "Default/Shaders/Particles/ParticleShader.gglsl";
			std::fstream inputStream(AssetPath, std::ios::in);

			size_t size = std::filesystem::file_size(AssetPath);
			std::string ComputeShaderSource;
			ComputeShaderSource.resize(size);

			inputStream.read(ComputeShaderSource.data(), size);
			const char* src = ComputeShaderSource.c_str();
			glShaderSource(GeoShaderID, 1, &src, NULL);
		}
		glCompileShader(GeoShaderID);
		CheckShader(GeoShaderID, "Geometry");


		PxShaderID = glCreateShader(GL_FRAGMENT_SHADER);
		{
			std::filesystem::path AssetPath = PathManager::GetEngineAssetsPath() / "Default/Shaders/Particles/ParticleShader.pglsl";
			std::fstream inputStream(AssetPath, std::ios::in);

			size_t size = std::filesystem::file_size(AssetPath);
			std::string ComputeShaderSource;
			ComputeShaderSource.resize(size);

			inputStream.read(ComputeShaderSource.data(), size);
			const char* src = ComputeShaderSource.c_str();
			glShaderSource(PxShaderID, 1, &src, NULL);
		}
		glCompileShader(PxShaderID);
		CheckShader(PxShaderID, "Fragment");


		ProgramID = glCreateProgram();
		glAttachShader(ProgramID, VtxShaderID);
		glAttachShader(ProgramID, GeoShaderID);
		glAttachShader(ProgramID, PxShaderID);
		glLinkProgram(ProgramID);

		CheckProgram(ProgramID);

		glBindVertexArray(0);

		CreateComputeShaderProgram(particleDrawer->GetProgressComputeShaderID(), particleDrawer->GetProgressProgramID(), "ParticleProgressShader.cglsl");
		CreateComputeShaderProgram(particleDrawer->GetSpawningComputeShaderID(), particleDrawer->GetSpawnProgramID(), "ParticleSpawnShader.cglsl");
		CreateComputeShaderProgram(particleDrawer->GetDestroyAllComputeShaderID(), particleDrawer->GetDestroyAllProgramID(), "DeleteAllParticlesShader.cglsl");

		return particleDrawer;
	}


	void OpenGL_GraphicsDevice::CreateComputeShaderProgram(unsigned& ComputeShaderID, unsigned& ComputeProgram, const char* name)
	{
		ComputeShaderID = glCreateShader(GL_COMPUTE_SHADER);
		{
			std::filesystem::path AssetPath = PathManager::GetEngineAssetsPath() / "Default/Shaders/Particles" / name;
			std::fstream inputStream(AssetPath, std::ios::in);

			size_t size = std::filesystem::file_size(AssetPath);
			std::string ComputeShaderSource;
			ComputeShaderSource.resize(size);

			inputStream.read(ComputeShaderSource.data(), size);
			const char* src = ComputeShaderSource.c_str();
			glShaderSource(ComputeShaderID, 1, &src, NULL);
		}
		glCompileShader(ComputeShaderID);
		CheckShader(ComputeShaderID, "Compute");


		ComputeProgram = glCreateProgram();
		glAttachShader(ComputeProgram, ComputeShaderID);
		glLinkProgram(ComputeProgram);

		CheckProgram(ComputeProgram);
	}

	void OpenGL_GraphicsDevice::CreateParticleShaderStorageBufferObject(unsigned& ParticleDataSSBO, unsigned& FreeListSSBO)
	{
		glGenBuffers(1, &ParticleDataSSBO);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, ParticleDataSSBO);
		glBufferData(GL_SHADER_STORAGE_BUFFER, Particles::maxParticles * sizeof(Particles::ParticleData), nullptr, GL_DYNAMIC_DRAW);
		std::vector<Particles::ParticleData> zeroes(Particles::maxParticles);
		glBufferSubData(GL_SHADER_STORAGE_BUFFER, 0, zeroes.size(), zeroes.data());

		std::vector<uint32_t> init(1 + Particles::maxParticles);
		init[0] = Particles::maxParticles;
		for (int i = 0; i < Particles::maxParticles; i++)
			init[1 + i] = i;

		glGenBuffers(1, &FreeListSSBO);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, FreeListSSBO);
		glBufferData(GL_SHADER_STORAGE_BUFFER, init.size() * sizeof(uint32_t), init.data(), GL_DYNAMIC_DRAW);
	}

	void OpenGL_GraphicsDevice::BindTexture(unsigned textureIndex)
	{
		glBindTexture(GL_TEXTURE_2D, textureIndex);
	}

	void OpenGL_GraphicsDevice::BindTexture(unsigned slot, unsigned textureIndex)
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, textureIndex);
	}

	//void OpenGL_GraphicsDevice::BindTexture(unsigned slot, Assets::Texture& texture)
	//{
	//	glActiveTexture(GL_TEXTURE0 + slot);
	//	glBindTexture(GL_TEXTURE_2D, texture.GetTextureID());
	//}

	void OpenGL_GraphicsDevice::BindShader(unsigned id)
	{
		glUseProgram(id);
	}

	//void OpenGL_GraphicsDevice::BindMaterial(Assets::Material& material)
	//{
	//	//materialBuffer.color = dataPtr->color
	//	material.GetBuffer().color = material.dataPtr->color;
	//	BindShader(material.GetProgramID());

	//	Assets::Texture& texture = material.GetTexture();
	//	if (texture.dataPtr)
	//		BindTexture(0, texture); // Change to albedo slot
	//}
}

