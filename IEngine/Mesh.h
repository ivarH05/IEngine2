#pragma once
#include "Object.h"
#include "Vector2.h"
#include "Vector3.h"
#include <vector>

namespace IEngine
{
    class Graphics;

    class Mesh : public Object
    {
    private:
        std::vector<float> _vertices;
        std::vector<Vector3> _normals;
        std::vector<Vector2> _uvs;

        friend class Graphics;

    public:
        const std::vector<float>& GetVertices() const { return _vertices; }
        const std::vector<Vector3>& GetNormals() const { return _normals; }
        const std::vector<Vector2>& GetUVs() const { return _uvs; }
        void SetVertices(const std::vector<float>& vertices);
        void SetUVs(const std::vector<Vector2>& uvs);
        void RecalculateNormals();
        virtual void OnDestroy() override;

        static Pointer<Mesh> Quad();
        static Pointer<Mesh> Cube();
    };
}