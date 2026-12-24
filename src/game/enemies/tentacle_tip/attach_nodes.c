/* BOTH GAMES | game > enemies > tentacle tip > attach_nodes.c */
/* The tentacle tip (enemy type 55): ten points on its body that other things are fixed to. Each is a bone of its
   skeleton and an offset from it. The first six follow one bone each; the last four follow the point half way between
   two limb bones (the pairs are in gTentaclePairBones).

   Games: Both games.
   Versions: Japanese. */
#include "tentacle_tip.h"

TentacleAttachNode gTentacleAttachNodes[10] = {
    { 11, { -15.0f,   0.0f,  20.0f } },
    { 11, {  15.0f,   0.0f,  20.0f } },
    { 10, {   0.0f,   0.0f,  25.0f } },
    { 11, { -15.0f,   0.0f, -20.0f } },
    { 11, {  15.0f,   0.0f, -20.0f } },
    { 10, {   0.0f,   0.0f, -25.0f } },
    {  7, {  -5.0f, -10.0f, -20.0f } },
    {  4, {   5.0f, -10.0f, -20.0f } },
    {  8, {   0.0f,   0.0f, -20.0f } },
    {  5, {   0.0f,   0.0f, -20.0f } },
};

TentaclePairBones gTentaclePairBones = { { 8, 5, 9, 6 } };
