#pragma once
#include "Object.h"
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

        friend class Graphics;

    public:
        const std::vector<float>& GetVertices() const { return _vertices; }
        const std::vector<Vector3>& GetNormals() const { return _normals; }
        void SetVertices(const std::vector<float>& vertices);
        void RecalculateNormals();
        virtual void OnDestroy() override;

        static Pointer<Mesh> Quad();
        static Pointer<Mesh> Cube();
    };
}