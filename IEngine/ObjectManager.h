#pragma once

#include <cstddef>
#include "Pointer.h"

namespace IEngine
{
    class ObjectManager
    {
    public:
        static std::size_t GenerateGUID();
        static void Destroy(Pointer<Object> object);
        static void ProcessDestructionQueue();
    };
}