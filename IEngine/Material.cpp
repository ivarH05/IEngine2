#include "Material.h"
#include "Graphics.h"
#include <utility>

namespace IEngine
{
	Material::Material(std::string vertexPath, std::string fragmentPath)
		: _vertexScript(std::move(vertexPath)), _fragmentScript(std::move(fragmentPath)), _lightingScript()
	{
	}

	void Material::SetShaderFiles(std::string vertexPath, std::string fragmentPath, std::string lightingPath)
	{
		if (_vertexScript == vertexPath && _fragmentScript == fragmentPath && _lightingScript == lightingPath)
			return;

		Graphics::ReleaseMaterial(this);
		_vertexScript = std::move(vertexPath);
		_fragmentScript = std::move(fragmentPath);
		_lightingScript = std::move(lightingPath);
	}

	void Material::SetUniform(const std::string& name, int value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetUniform(const std::string& name, float value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetUniform(const std::string& name, const Vector2& value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetUniform(const std::string& name, const Vector3& value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetUniform(const std::string& name, const Vector4& value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetUniform(const std::string& name, const Color& value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetUniform(const std::string& name, const Pointer<Texture2D>& value)
	{
		_uniforms.insert_or_assign(name, value);
	}

	void Material::SetDepthTestEnabled(bool enabled)
	{
		_depthTestEnabled = enabled;
	}

	void Material::SetDepthFunction(DepthFunction function)
	{
		_depthFunction = function;
	}

	void Material::SetDepthWriteEnabled(bool enabled)
	{
		_depthWriteEnabled = enabled;
	}

	void Material::SetCullingMode(CullingMode mode)
	{
		_faceCullingMode = mode;
	}

	void Material::SetTransparency(bool transparent)
	{
		_transparent = transparent;
	}

	bool Material::IsTransparent() const
	{
		return _transparent;
	}

	void Material::SetRenderStage(RenderStage stage)
	{
		_renderStage = stage;
	}

	RenderStage Material::GetRenderStage() const
	{
		if (_renderStage != RenderStage::Automatic)
			return _renderStage;

		return _transparent ? RenderStage::Transparent : RenderStage::Opaque;
	}

	void Material::OnDestroy()
	{
		Graphics::ReleaseMaterial(this);
	}
}
