#include "ObjectManager.h"
#include "Object.h"
#include <algorithm>
#include <cstdint>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

namespace IEngine
{
    namespace
    {
        std::vector<Pointer<Object>>& PendingDestruction()
        {
            static std::vector<Pointer<Object>> pendingDestruction;
            return pendingDestruction;
        }
    }

    std::size_t ObjectManager::GenerateGUID()
    {
        static std::random_device rd;
        static std::mt19937_64 generator(rd());

        return generator();
    }

    void ObjectManager::Destroy(Pointer<Object> object)
    {
        if (object == nullptr)
            return;

        auto& pendingDestruction = PendingDestruction();
        if (std::find(pendingDestruction.begin(), pendingDestruction.end(), object) == pendingDestruction.end())
            pendingDestruction.push_back(std::move(object));
    }

    void ObjectManager::ProcessDestructionQueue()
    {
        std::vector<Pointer<Object>> pendingDestruction;
        pendingDestruction.swap(PendingDestruction());

        for (auto& object : pendingDestruction)
            Object::DestroyImmediate(object);
    }
}