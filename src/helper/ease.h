#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

// ref: https://easings.net/ 
// port of my unity ease library
namespace Ease
{
    typedef enum EaseType
    {
        Linear,
        InSine, OutSine, InOutSine,
        InQuad, OutQuad, InOutQuad,
        InCubic, OutCubic, InOutCubic,
        InQuart, OutQuart, InOutQuart,
        InQuint, OutQuint, InOutQuint,
        InExpo, OutExpo, InOutExpo,
        InBack, OutBack, InOutBack,
        InElastic, OutElastic, InOutElastic,
        InBounce, OutBounce, InOutBounce
    };

    inline float Linear(float t) { return t; }

    inline float InSine(float t) { return 1.f - glm::cos((t * glm::pi<float>()) / 2.f); }
    inline float OutSine(float t) { return glm::sin((t * glm::pi<float>()) / 2.f); }
    inline float InOutSine(float t) { return -(glm::cos(glm::pi<float>() * t) - 1.f) / 2.f; }

    inline float InQuad(float t) { return t * t; }
    inline float OutQuad(float t) { return 1.f - (1.f - t) * (1.f - t); }
    inline float InOutQuad(float t) { return t < 0.5f ? 2.f * t * t : 1.f - glm::pow(-2.f * t + 2.f, 2.f) / 2.f; }

    inline float InCubic(float t) { return t * t * t; }
    inline float OutCubic(float t) { return 1.f - glm::pow(1.f - t, 3.f); }
    inline float InOutCubic(float t) { return t < 0.5f ? 4.f * t * t * t : 1.f - glm::pow(-2.f * t + 2.f, 3.f) / 2.f; }

    inline float InQuart(float t) { return t * t * t * t; }
    inline float OutQuart(float t) { return 1.f - glm::pow(1.f - t, 4.f); }
    inline float InOutQuart(float t) { return t < 0.5f ? 8.f * t * t * t * t : 1.f - glm::pow(-2.f * t + 2.f, 4.f) / 2.f; }

    inline float InQuint(float t) { return t * t * t * t * t; }
    inline float OutQuint(float t) { return 1.f - glm::pow(1.f - t, 5.f); }
    inline float InOutQuint(float t) { return t < 0.5f ? 16.f * t * t * t * t * t : 1.f - glm::pow(-2.f * t + 2.f, 5.f) / 2.f; }

    inline float InExpo(float t) { return t == 0.f ? 0.f : glm::pow(2.f, 10.f * t - 10.f); }
    inline float OutExpo(float t) { return t == 1.f ? 1.f : 1.f - glm::pow(2.f, -10.f * t); }
    inline float InOutExpo(float t)
    {
        if (t == 0.f) return 0.f;
        if (t == 1.f) return 1.f;
        return t < 0.5f ? glm::pow(2.f, 20.f * t - 10.f) / 2.f : (2.f - glm::pow(2.f, -20.f * t + 10.f)) / 2.f;
    }

    inline float InBack(float t)
    {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.f;
        return c3 * t * t * t - c1 * t * t;
    }

    inline float OutBack(float t)
    {
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.f;
        return 1.f + c3 * glm::pow(t - 1.f, 3.f) + c1 * glm::pow(t - 1.f, 2.f);
    }

    inline float InOutBack(float t)
    {
        const float c1 = 1.70158f;
        const float c2 = c1 * 1.525f;
        return t < 0.5f
            ? (glm::pow(2.f * t, 2.f) * ((c2 + 1.f) * 2.f * t - c2)) / 2.f
            : (glm::pow(2.f * t - 2.f, 2.f) * ((c2 + 1.f) * (t * 2.f - 2.f) + c2) + 2.f) / 2.f;
    }

    inline float InElastic(float t)
    {
        const float c4 = glm::two_pi<float>() / 3.f;
        if (t == 0.f) return 0.f;
        if (t == 1.f) return 1.f;
        return -glm::pow(2.f, 10.f * t - 10.f) * glm::sin((t * 10.f - 10.75f) * c4);
    }

    inline float OutElastic(float t)
    {
        const float c4 = glm::two_pi<float>() / 3.f;
        if (t == 0.f) return 0.f;
        if (t == 1.f) return 1.f;
        return glm::pow(2.f, -10.f * t) * glm::sin((t * 10.f - 0.75f) * c4) + 1.f;
    }

    inline float InOutElastic(float t)
    {
        const float c5 = glm::two_pi<float>() / 4.5f;
        if (t == 0.f) return 0.f;
        if (t == 1.f) return 1.f;
        return t < 0.5f
            ? -(glm::pow(2.f, 20.f * t - 10.f) * glm::sin((20.f * t - 11.125f) * c5)) / 2.f
            : (glm::pow(2.f, -20.f * t + 10.f) * glm::sin((20.f * t - 11.125f) * c5)) / 2.f + 1.f;
    }

    inline float OutBounce(float t)
    {
        const float n1 = 7.5625f;
        const float d1 = 2.75f;

        if (t < 1.f / d1)
        {
            return n1 * t * t;
        }
        if (t < 2.f / d1)
        {
            t -= 1.5f / d1;
            return n1 * t * t + 0.75f;
        }
        if (t < 2.5f / d1)
        {
            t -= 2.25f / d1;
            return n1 * t * t + 0.9375f;
        }
        t -= 2.625f / d1;
        return n1 * t * t + 0.984375f;
    }

    inline float InBounce(float t) { return 1.f - OutBounce(1.f - t); }

    inline float InOutBounce(float t)
    {
        return t < 0.5f
            ? (1.f - OutBounce(1.f - 2.f * t)) / 2.f
            : (1.f + OutBounce(2.f * t - 1.f)) / 2.f;
    }

    inline float Evaluate(EaseType easeType, float t) 
    {
        switch (easeType)
        {
            case EaseType::Linear: return Linear(t);
        
            case EaseType::InSine: return InSine(t);
            case EaseType::OutSine: return OutSine(t);
            case EaseType::InOutSine: return InOutSine(t);
            
            case EaseType::InQuad: return InQuad(t);
            case EaseType::OutQuad: return OutQuad(t);
            case EaseType::InOutQuad: return InOutQuad(t);
            
            case EaseType::InCubic: return InCubic(t);
            case EaseType::OutCubic: return OutCubic(t);
            case EaseType::InOutCubic: return InOutCubic(t);
            
            case EaseType::InQuart: return InQuart(t);
            case EaseType::OutQuart: return OutQuart(t);
            case EaseType::InOutQuart: return InOutQuart(t);
            
            case EaseType::InQuint: return InQuint(t);
            case EaseType::OutQuint: return OutQuint(t);
            case EaseType::InOutQuint: return InOutQuint(t);
            
            case EaseType::InExpo: return InExpo(t);
            case EaseType::OutExpo: return OutExpo(t);
            case EaseType::InOutExpo: return InOutExpo(t);
            
            case EaseType::InBack: return InBack(t);
            case EaseType::OutBack: return OutBack(t);
            case EaseType::InOutBack: return InOutBack(t);
            
            case EaseType::InElastic: return InElastic(t);
            case EaseType::OutElastic: return OutElastic(t);
            case EaseType::InOutElastic: return InOutElastic(t);
            
            case EaseType::InBounce: return InBounce(t);
            case EaseType::OutBounce: return OutBounce(t);
            case EaseType::InOutBounce: return InOutBounce(t);
        }
    }
}