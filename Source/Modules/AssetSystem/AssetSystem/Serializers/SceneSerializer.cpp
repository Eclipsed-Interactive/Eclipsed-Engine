#pragma once

#include <Assets/Types/Scene.h>
#include "Assets.h"

#include "Serialization/SerializerRegistrator.hpp"
#include <charconv>

#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

using namespace Eclipse;

rapidjson::Value SceneToJson(const Scene& v, rapidjson::Document::AllocatorType& allocator)
{
    const std::string guid = v.IsReady() ? v.GetGUID().ToString() : "";
    return rapidjson::Value(guid.c_str(), guid.size(), allocator);
}

void JsonToScene(void* v, const rapidjson::Value& sv)
{
    Scene* clip = static_cast<Scene*>(v);
    *clip = Scene();

    const rapidjson::Value* str = nullptr;
    if (sv.IsString())
        str = &sv;
    else if (sv.IsObject() && sv.HasMember("guid") && sv["guid"].IsString())
        str = &sv["guid"];
    else return;


    const std::string guidStr(str->GetString(), str->GetStringLength());
    if (guidStr.size() != 32)
        return;

    try
    {
        GUID guid;
        guid.FromString(guidStr);
        *clip = Assets::Load<Scene>(guid);
    }
    catch (...)
    {
        // Asset was deleted or never imported: leave the field empty instead of failing the whole scene load.
    }
}

REGISTER(Scene, SceneToJson, JsonToScene);