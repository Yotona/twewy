#include "Interface/Debug/ChkBtlEnm.h"

ChkBtlEnmSelectorTemplate ChkBtlEnm_SelectorTemplate = {
    .sequenceName = ChkBtlEnm_SequenceName,
    .animation =
        {
                    .bits_0_1          = 1,
                    .dataType          = 0,
                    .bit_6             = 0,
                    .bits_7_9          = 5,
                    .bits_10_11        = 0,
                    .bits_12_13        = 1,
                    .bits_14_15        = 0,
                    .unk_02.raw        = 0x400,
                    .pos               = {128, 96},
                    .frameInfoCallback = ChkBtlEnm_GetFrameInfo,
                    .callbackArg       = 0,
                    .owner             = NULL,
                    .binIden           = &ChkBtl_SelectorBin,
                    .unk_18            = 0,
                    .packIndex         = 0,
                    .unk_1C            = 5,
                    .unk_1E            = 0,
                    .unk_20            = 8,
                    .unk_22            = 1,
                    .unk_24            = 0,
                    .unk_26            = 6,
                    .unk_28            = 7,
                    .animIndex         = 0,
                    },
};

ChkBtlSetting ChkBtlEnm_Settings[CHKBTLENM_GROUP_COUNT * CHKBTLENM_FIELD_COUNT] = {
    { ChkBtlEnm_Label0Id, FALSE},
    {ChkBtlEnm_Label0Ver, FALSE},
    {ChkBtlEnm_Label0Num, FALSE},
    { ChkBtlEnm_Label1Id, FALSE},
    {ChkBtlEnm_Label1Ver, FALSE},
    {ChkBtlEnm_Label1Num, FALSE},
    { ChkBtlEnm_Label2Id, FALSE},
    {ChkBtlEnm_Label2Ver, FALSE},
    {ChkBtlEnm_Label2Num, FALSE},
};

// clang-format off
const ChkBtlEnemyCatalog ChkBtlEnm_Catalog = {
    .types = {
        {0, 0, 2, "オタマノイズ"},              // Tadpole Noise
        {0, 1, 12, "カエルノイズ"},             // Frog Noise
        {0, 2, 3, "オオカミノイズ"},            // Wolf Noise
        {0, 3, 3, "クマノイズ"},                // Bear Noise
        {0, 4, 2, "雑魚小コウモリ"},            // Small bat (minion)
        {0, 6, 3, "サメノイズ"},                // Shark Noise
        {0, 10, 4, "ワイバーン"},               // Wyvern
        {0, 11, 4, "カラスノイズ"},             // Crow Noise
        {0, 12, 5, "カマイタチノイズ"},         // Kamaitachi Noise
        {0, 13, 6, "ヤマアラシ"},               // Porcupine
        {0, 14, 4, "サイ"},                     // Rhino
        {0, 15, 3, "ゾウ"},                     // Elephant
        {0, 19, 4, "クラゲノイズ"},             // Jellyfish Noise
        {0, 21, 3, "ペンギンノイズ"},           // Penguin Noise
        {0, 22, 2, "モグラノイズ"},             // Mole Noise
        {0, 23, 3, "キツネノイズ"},             // Fox Noise
        {0, 24, 3, "カンガルー"},               // Kangaroo
        {0, 26, 7, "ブタ"},                     // Pig
        {0, 26, 5, "ブタ（メタル）"},           // Pig (metal)
        {0, 26, 6, "ブタ（○匹の逃げ惑う）"},   // Pig (N fleeing)
        {0, 26, 1, "ブタ（眠る）"},             // Pig (sleeping)
        {0, 26, 11, "ブタ（バッジ限定）"},      // Pig (pin-restricted)
        {0, 26, 3, "ブタ（Ｎｏ）"},             // Pig (No)
        {0, 26, 3, "ブタ（時限）"},             // Pig (timed)
        {0, 26, 4, "ブタ（分身）"},             // Pig (clones)
        {0, 26, 4, "ブタ（消える）"},           // Pig (vanishing)
        {0, 26, 2, "ブタ（コンボ制限）"},       // Pig (combo-limited)
        {0, 26, 2, "ブタ（タイミング）"},       // Pig (timing)
        {0, 26, 1, "ブタ（悪魔）"},             // Pig (devil)
        {0, 26, 1, "ブタ（まぎれる）"},         // Pig (blends in)
        {0, 28, 6, "人型ノイズ"},               // Humanoid Noise
        {0, 44, 5, "カニノイズ"},               // Crab Noise
        {1, 0, 2, "ボス小コウモリ"},            // Boss small bat
        {1, 0, 2, "ボスコウモリ"},              // Boss bat
        {1, 1, 1, "ボスカラス"},                // Boss crow
        {1, 2, 1, "トラボスフェイズ1"},         // Tiger boss phase 1
        {1, 2, 1, "トラボスフェイズ2"},         // Tiger boss phase 2
        {1, 2, 1, "トラボスフェイズ3"},         // Tiger boss phase 3
        {1, 2, 1, "トラボスフェイズ4"},         // Tiger boss phase 4
        {1, 2, 1, "トラボスフェイズ5"},         // Tiger boss phase 5
        {1, 2, 1, "トラボスシークレット"},      // Tiger boss secret
        {1, 2, 2, "トラボスフェイズ3影分身B"},  // Tiger boss phase 3 shadow clone B
        {1, 2, 1, "トラボスフェイズ4影分身B"},  // Tiger boss phase 4 shadow clone B
        {1, 3, 1, "ライオンボスシーケンス1"},   // Lion boss sequence 1
        {1, 3, 3, "ライオンボスシーケンス2"},   // Lion boss sequence 2
        {1, 3, 1, "ライオンボスシーケンス3"},   // Lion boss sequence 3
        {1, 3, 1, "ライオンボスシーケンス4"},   // Lion boss sequence 4
        {1, 3, 1, "ライオンボスシークレット"},  // Lion boss secret
        {1, 4, 1, "ヒツジボス"},                // Sheep boss
        {1, 5, 5, "コブラボス頭"},              // Cobra boss head
        {1, 5, 1, "コブラボス 拘束ショット"},   // Cobra boss binding shot
        {1, 6, 5, "ドラゴンボス"},              // Dragon boss
        {1, 6, 1, "ドラゴンボス 拘束ショット"}, // Dragon boss binding shot
        {1, 10, 6, "死神ビイト　1回目"},        // Reaper Beat, 1st fight
        {1, 11, 1, "上級１"},                   // Senior 1
        {1, 15, 3, "中級死神リーダーUG"},       // Mid-rank Reaper leader UG
        {1, 15, 3, "中級死神リーダーRG"},       // Mid-rank Reaper leader RG
        {1, 16, 3, "中級死神副リーダーUG"},     // Mid-rank Reaper sub-leader UG
        {1, 16, 3, "中級死神副リーダーRG"},     // Mid-rank Reaper sub-leader RG
        {2, 1, 1, "敵シキ"},                    // Enemy Shiki
    },
    .unk_2D0        = 50,
    .categoryLabels = {ChkBtlEnm_CategoryEnm, ChkBtlEnm_CategoryBoss},
};
// clang-format on
