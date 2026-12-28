#include "global.h"
#include "daycare.h"
#include "pokemon.h"
#include "random.h"
#include "trait_inheritence.h"

#define CHOOSE_32_16 601080390u
#define CHOOSE_30_15 155117520u

// n choose k table size: 16×16
// skip k = 0 column

static u32 PASCAL[15][16] = {
    { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 },
    { 3, 6, 10, 15, 21, 28, 36, 45, 55, 66, 78, 91, 105, 120, 136, 153 },
    { 4, 10, 20, 35, 56, 84, 120, 165, 220, 286, 364, 455, 560, 680, 816, 969 },
    { 5, 15, 35, 70, 126, 210, 330, 495, 715, 1001, 1365, 1820, 2380, 3060, 3876, 4845 },
    { 6, 21, 56, 126, 252, 462, 792, 1287, 2002, 3003, 4368, 6188, 8568, 11628, 15504, 20349 },
    { 7, 28, 84, 210, 462, 924, 1716, 3003, 5005, 8008, 12376, 18564, 27132, 38760, 54264, 74613 },
    { 8, 36, 120, 330, 792, 1716, 3432, 6435, 11440, 19448, 31824, 50388, 77520, 116280, 170544, 245157 },
    { 9, 45, 165, 495, 1287, 3003, 6435, 12870, 24310, 43758, 75582, 125970, 203490, 319770, 490314, 735471 },
    { 10, 55, 220, 715, 2002, 5005, 11440, 24310, 48620, 92378, 167960, 293930, 497420, 817190, 1307504, 2042975 },
    { 11, 66, 286, 1001, 3003, 8008, 19448, 43758, 92378, 184756, 352716, 646646, 1144066, 1961256, 3268760, 5311735 },
    { 12, 78, 364, 1365, 4368, 12376, 31824, 75582, 167960, 352716, 705432, 1352078, 2496144, 4457400, 7726160, 13037895 },
    { 13, 91, 455, 1820, 6188, 18564, 50388, 125970, 293930, 646646, 1352078, 2704156, 5200300, 9657700, 17383860, 30421755 },
    { 14, 105, 560, 2380, 8568, 27132, 77520, 203490, 497420, 1144066, 2496144, 5200300, 10400600, 20058300, 37442160, 67863915 },
    { 15, 120, 680, 3060, 11628, 38760, 116280, 319770, 817190, 1961256, 4457400, 9657700, 20058300, 40116600, 77558760, 145422675 },
    { 16, 136, 816, 3876, 15504, 54264, 170544, 490314, 1307504, 3268760, 7726160, 17383860, 37442160, 77558760, 155117520, 300540195 },
};

static u32 choose(u32 n, u32 k)
{
    if (k == 0 || n == k)
    {
        return 1;
    }
    else if (k > n)
    {
        return 0;
    }
    fatal_assertf((n - k < 16) && k <= 16, "n Choose k index out of bounds. n = %d, k = %d", n, k);
    return PASCAL[n - k - 1][k - 1];
}

static u32 GenerateRandomMask32()
{
    u32 seed = RandomUniform(RNG_DAYCARE_MAKE_EGG, 0, CHOOSE_32_16 - 1);
    s32 ones = 16;
    u32 mask = 0;
    for (s32 bit = 31; bit >= 0 && ones >= 0; bit-- )
    {
        u32 nCk = choose(bit, ones);
        if (seed >= nCk)
        {
            seed -= nCk;
            mask |= (1 << bit);
            ones--;
        }
    }
    return mask;
}

static u32 GenerateRandomMask30()
{
    u32 seed = RandomUniform(RNG_DAYCARE_MAKE_EGG, 0, CHOOSE_30_15 - 1);
    s32 ones = 15;
    u32 mask = 0;
    for (s32 bit = 29; bit >= 0 && ones >= 0; bit-- )
    {
        u32 nCk = choose(bit, ones);
        if (seed >= nCk)
        {
            seed -= nCk;
            mask |= (1 << bit);
            ones--;
        }
    }
    return mask;
}

u32 BlendPersonality(struct DayCare *daycare)
{
    u32 personality1 = GetBoxMonData(&daycare->mons[0].mon, MON_DATA_PERSONALITY);
    u32 personality2 = GetBoxMonData(&daycare->mons[1].mon, MON_DATA_PERSONALITY);
    u32 mask = GenerateRandomMask32();
    return (personality1 & mask) | (personality2 & ~mask);
}

u32 BlendIVs(struct DayCare *daycare)
{
    u32 ivs1 = GetBoxMonData(&daycare->mons[0].mon, MON_DATA_IVS);
    u32 ivs2 = GetBoxMonData(&daycare->mons[1].mon, MON_DATA_IVS);
    u32 mask = GenerateRandomMask30();
    return (ivs1 & mask) | (ivs2 & ~mask);
}

