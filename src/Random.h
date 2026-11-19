#pragma once

#include <cstdint>

class Random
{
public:
    Random()
    {
        Seed(0x9E3779B97F4A7C15ULL, 0);
    }

    explicit Random(uint64_t seed, uint64_t stream = 0)
    {
        Seed(seed, stream);
    }

    void Seed(uint64_t seed, uint64_t stream = 0)
    {
        baseSeed = seed;
        baseStream = stream;
        state = 0;
        inc = (Mix(stream) << 1) | 1ULL;
        NextU32();
        state += Mix(seed);
        NextU32();
    }

    Random Stream(uint64_t id) const
    {
        return Random(baseSeed, Mix(baseStream) ^ Mix(id + 1));
    }

    uint64_t SeedValue() const
    {
        return baseSeed;
    }

    uint32_t NextU32()
    {
        uint64_t old = state;
        state = old * 6364136223846793005ULL + inc;

        uint32_t xorshifted = (uint32_t)(((old >> 18u) ^ old) >> 27u);
        uint32_t rot = (uint32_t)(old >> 59u);

        return (xorshifted >> rot) | (xorshifted << ((0u - rot) & 31u));
    }

    uint32_t Below(uint32_t bound)
    {
        if (bound == 0)
        {
            return 0;
        }

        uint32_t threshold = (0u - bound) % bound;

        for (;;)
        {
            uint32_t r = NextU32();

            if (r >= threshold)
            {
                return r % bound;
            }
        }
    }

    int Int(int minInclusive, int maxInclusive)
    {
        if (maxInclusive < minInclusive)
        {
            int t = minInclusive;
            minInclusive = maxInclusive;
            maxInclusive = t;
        }

        uint32_t span = (uint32_t)(maxInclusive - minInclusive) + 1u;

        if (span == 0)
        {
            return (int)NextU32();
        }

        return minInclusive + (int)Below(span);
    }

    float Float01()
    {
        return (NextU32() >> 8) * (1.0f / 16777216.0f);
    }

    float Float(float minValue, float maxValue)
    {
        return minValue + (maxValue - minValue) * Float01();
    }

    bool Chance(float probability)
    {
        return Float01() < probability;
    }

    float AngleDeg()
    {
        return Float01() * 360.0f;
    }

    template <typename T>
    void Shuffle(T *items, int count)
    {
        for (int i = count - 1; i > 0; --i)
        {
            int j = (int)Below((uint32_t)(i + 1));
            T tmp = items[i];
            items[i] = items[j];
            items[j] = tmp;
        }
    }

private:
    static uint64_t Mix(uint64_t z)
    {
        z += 0x9E3779B97F4A7C15ULL;
        z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
        z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
        return z ^ (z >> 31);
    }

    uint64_t state;
    uint64_t inc;
    uint64_t baseSeed;
    uint64_t baseStream;
};
