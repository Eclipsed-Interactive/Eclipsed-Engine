#pragma once

#include "Core/Math/Vector/Vector2.h"
#include <vector>

namespace Eclipse
{
    struct Character
    {
        unsigned textureID;
        Math::Vector2i size;
        Math::Vector2i bearing;
        int advance;
    };
    
    struct InternalFont
    {
        void ResizeFontTextureSize(int NewFontTextureSize)
        {
            myCharTexture.resize(NewFontTextureSize);
        }

        bool CharacterExists(char aChar)
        {
            return aChar < myCharTexture.size();
        }

        Character& GetCharTexture(char aChar)
        {
            return myCharTexture[aChar];
        }

        float GetBiggestCharacterHeight()
        {
            return maxCharacterHeight;
        }

        void SetBiggestCharacterHeight(float aBiggestCharacter)
        {
            maxCharacterHeight = aBiggestCharacter;
        }

    private:
        std::vector<Character> myCharTexture;
        float maxCharacterHeight;
    };
}
