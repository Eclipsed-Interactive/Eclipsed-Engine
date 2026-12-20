#pragma once

#include <Assets/Types/Font.h>
#include "Assets.h"

#include "Serialization/SerializerRegistrator.hpp"

#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

using namespace Eclipse;

rapidjson::Value FontToJson(const Font& v, rapidjson::Document::AllocatorType& allocator)
{
	rapidjson::Value obj(rapidjson::kObjectType);
	const std::string guid = v.IsReady() ? v.GetGUID().ToString() : "";
	obj.AddMember("guid", rapidjson::Value(guid.c_str(), guid.size(), allocator), allocator);

	return obj;
}

void JsonToFont(void* v, const rapidjson::Value& sv)
{
    Font* font = static_cast<Font*>(v);
    *font = Font();

    if (!sv.IsObject() || !sv.HasMember("guid") || !sv["guid"].IsString())
        return;

    const std::string guidStr(sv["guid"].GetString(), sv["guid"].GetStringLength());
    if (guidStr.size() != 32) 
        return; 

    try
    {
        GUID guid;
        guid.FromString(guidStr);
        *font = Assets::Load<Font>(guid);
    }
    catch (...)
    {
        // Asset was deleted or never imported: leave the field empty instead of failing the whole scene load.
    }
}

REGISTER(Font, FontToJson, JsonToFont);