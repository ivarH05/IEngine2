#pragma once
#include "Object.h"
#include "Pointer.h"
#include "Vector2.h"
#include "Vector3.h"
#include "Vector4.h"
#include "Color.h"
#include "Texture2D.h"
#include <string>
#include <unordered_map>
#include <variant>

namespace IEngine
{
    enum class DepthFunction
    {
        Never,
        Less,
        Equal,
        LessOrEqual,
        Greater,
        NotEqual,
        GreaterOrEqual,
        Always
    };

    enum class CullingMode
    {
        BackFace,
        FrontFace,
        None
    };

    enum class RenderStage
    {
        Automatic = -1,
        Opaque,
        AfterOpaque,
        Transparent,
        AfterTransparent,
        AfterPostProcessing,
        Count
    };

    class MaterialDataUploader;
    class MeshDrawer;
    class Material : public Object
    {
    private:
        using UniformValue = std::variant<int, float, Vector2, Vector3, Vector4, Color, Pointer<Texture2D>>;

        std::string _vertexScript = "Engine/Rendering/Shaders/DefaultVertexShader.glsl";
        std::string _fragmentScript = "Engine/Rendering/Shaders/DefaultFragmentShader.glsl";
        std::string _lightingScript = "Engine/Rendering/Shaders/DefaultLightingShader.glsl";
        std::unordered_map<std::string, UniformValue> _uniforms;
        bool _depthTestEnabled = true;
        DepthFunction _depthFunction = DepthFunction::Less;
        bool _depthWriteEnabled = true;
        CullingMode _faceCullingMode = CullingMode::BackFace;
        bool _transparent = false;
        RenderStage _renderStage = RenderStage::Automatic;

        friend class MaterialDataUploader;
        friend class MeshDrawer;

    protected:
        Material(std::string vertexPath, std::string fragmentPath);

    public:
        Material() = default;
        // Pass a lighting path only if the fragment shader calls ApplyLighting.
        void SetShaderFiles(std::string vertexPath, std::string fragmentPath, std::string lightingPath = "");
        const std::string& GetVertexShaderPath() const { return _vertexScript; }
        const std::string& GetFragmentShaderPath() const { return _fragmentScript; }
        const std::string& GetLightingShaderPath() const { return _lightingScript; }
        void SetUniform(const std::string& name, int value);
        void SetUniform(const std::string& name, float value);
        void SetUniform(const std::string& name, const Vector2& value);
        void SetUniform(const std::string& name, const Vector3& value);
        void SetUniform(const std::string& name, const Vector4& value);
        void SetUniform(const std::string& name, const Color& value);
        void SetUniform(const std::string& name, const Pointer<Texture2D>& value);
        void SetDepthTestEnabled(bool enabled);
        void SetDepthFunction(DepthFunction function);
        void SetDepthWriteEnabled(bool enabled);
        void SetCullingMode(CullingMode mode);
        void SetTransparency(bool transparent);
        bool IsTransparent() const;
        void SetRenderStage(RenderStage stage);

        RenderStage GetRenderStage() const;
        virtual void OnDestroy() override;
    };
}