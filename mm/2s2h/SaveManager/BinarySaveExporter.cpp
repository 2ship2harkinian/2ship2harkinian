#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>

#include "2s2h/BenGui/Notification.h"
#include "2s2h/SaveManager/SaveManager.h"
#include <ship/utils/binarytools/BinaryWriter.h>
#include <string>
#include <spdlog/spdlog.h>
#include <ship/Context.h>
#include <ship/window/Window.h>
#include "BenJsonConversions.hpp"
#include "BenPort.h"

extern "C" {
#include "z64save.h"
#include "z64math.h"
#include "macros.h"
#include "src/overlays/gamestates/ovl_file_choose/z_file_select.h"
extern FileSelectState* gFileSelectState;
}

int SaveManager_ReadSaveFile(const std::filesystem::path& fileName, nlohmann::json& j);

using json = nlohmann::json;

void WriteSaveToBinary(Save* save, std::shared_ptr<Ship::BinaryWriter> writer) {
    // Save
    writer->Write(save->entrance);
    writer->Write(save->equippedMask);
    writer->Write(save->isFirstCycle);
    writer->Write(save->unk_06);
    writer->Write(save->linkAge);
    writer->Write(save->cutsceneIndex);
    writer->Write(save->time);
    writer->Write(save->owlWarpId);
    writer->Write(save->isNight);
    writer->Write(save->timeSpeedOffset);
    writer->Write(save->day);
    writer->Write(save->eventDayCount);
    writer->Write(save->playerForm);
    writer->Write(save->snowheadCleared);
    writer->Write(save->hasTatl);
    writer->Write(save->isOwlSave);

    // Save.SaveInfo.SavePlayerData
    writer->Write(&save->saveInfo.playerData.newf[0], sizeof(save->saveInfo.playerData.newf));
    writer->Write(save->saveInfo.playerData.threeDayResetCount);
    writer->Write(&save->saveInfo.playerData.playerName[0], sizeof(save->saveInfo.playerData.playerName));
    writer->Write(save->saveInfo.playerData.healthCapacity);
    writer->Write(save->saveInfo.playerData.health);
    writer->Write(save->saveInfo.playerData.magicLevel);
    writer->Write(save->saveInfo.playerData.magic);
    writer->Write(save->saveInfo.playerData.rupees);
    writer->Write(save->saveInfo.playerData.swordHealth);
    writer->Write(save->saveInfo.playerData.tatlTimer);
    writer->Write(save->saveInfo.playerData.isMagicAcquired);
    writer->Write(save->saveInfo.playerData.isDoubleMagicAcquired);
    writer->Write(save->saveInfo.playerData.doubleDefense);
    writer->Write(save->saveInfo.playerData.unk_1F);
    writer->Write(save->saveInfo.playerData.owlWarpId);
    writer->Write((u8)0); // Align
    writer->Write(save->saveInfo.playerData.owlActivationFlags);
    writer->Write(save->saveInfo.playerData.unk_24);
    writer->Write((u8)0); // Align
    writer->Write(save->saveInfo.playerData.savedSceneId);

    // Save.SaveInfo.ItemEquips
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            writer->Write(save->saveInfo.equips.buttonItems[i][j]);
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            writer->Write(save->saveInfo.equips.cButtonSlots[i][j]);
        }
    }
    writer->Write(save->saveInfo.equips.equipment);
    writer->Write((s16)0); // Align

    // Save.SaveInfo.Inventory
    for (int i = 0; i < ARRAY_COUNT(save->saveInfo.inventory.items); i++) {
        writer->Write(save->saveInfo.inventory.items[i]);
    }
    for (int i = 0; i < ARRAY_COUNT(save->saveInfo.inventory.ammo); i++) {
        writer->Write(save->saveInfo.inventory.ammo[i]);
    }
    writer->Write(save->saveInfo.inventory.upgrades);
    writer->Write(save->saveInfo.inventory.questItems);
    for (int i = 0; i < ARRAY_COUNT(save->saveInfo.inventory.dungeonItems); i++) {
        writer->Write(save->saveInfo.inventory.dungeonItems[i]);
    }
    for (int i = 0; i < ARRAY_COUNT(save->saveInfo.inventory.dungeonKeys); i++) {
        writer->Write(save->saveInfo.inventory.dungeonKeys[i]);
    }
    writer->Write(save->saveInfo.inventory.defenseHearts);
    for (int i = 0; i < ARRAY_COUNT(save->saveInfo.inventory.strayFairies); i++) {
        writer->Write(save->saveInfo.inventory.strayFairies[i]);
    }
    for (int i = 0; i < ARRAY_COUNT(save->saveInfo.inventory.dekuPlaygroundPlayerName); i++) {
        char* dekuPlayerName = save->saveInfo.inventory.dekuPlaygroundPlayerName[i];
        writer->Write(&dekuPlayerName[0], sizeof(dekuPlayerName));
    }
    writer->Write((s16)0); // Align

    // Save.SaveInfo
    for (int i = 0; i < 120; i++) {
        writer->Write(save->saveInfo.permanentSceneFlags[i].chest);
        writer->Write(save->saveInfo.permanentSceneFlags[i].switch0);
        writer->Write(save->saveInfo.permanentSceneFlags[i].switch1);
        writer->Write(save->saveInfo.permanentSceneFlags[i].clearedRoom);
        writer->Write(save->saveInfo.permanentSceneFlags[i].collectible);
        writer->Write(save->saveInfo.permanentSceneFlags[i].unk_14);
        writer->Write(save->saveInfo.permanentSceneFlags[i].rooms);
    }
    for (int i = 0; i < 0x54; i++) {
        writer->Write(save->saveInfo.unk_DF4[i]);
    }
    for (int i = 0; i < 3; i++) {
        writer->Write(save->saveInfo.dekuPlaygroundHighScores[i]);
    }
    writer->Write(save->saveInfo.pictoFlags0);
    writer->Write(save->saveInfo.pictoFlags1);
    writer->Write(save->saveInfo.unk_E5C);
    writer->Write(save->saveInfo.unk_E60);
    for (int i = 0; i < 7; i++) {
        writer->Write(save->saveInfo.alienInfo[i]);
    }
    for (int i = 0; i < 7; i++) {
        writer->Write(save->saveInfo.scenesVisible[i]);
    }
    writer->Write(save->saveInfo.skullTokenCount);
    writer->Write(save->saveInfo.unk_EA0);
    writer->Write(save->saveInfo.unk_EA4);
    for (int i = 0; i < 2; i++) {
        writer->Write(save->saveInfo.unk_EA8[i]);
    }
    writer->Write(save->saveInfo.stolenItems);
    writer->Write(save->saveInfo.unk_EB4);
    for (int i = 0; i < HS_MAX; i++) {
        writer->Write(save->saveInfo.highScores[i]);
    }
    for (int i = 0; i < 100; i++) {
        writer->Write(save->saveInfo.weekEventReg[i]);
    }
    writer->Write(save->saveInfo.regionsVisited);
    writer->Write(save->saveInfo.worldMapCloudVisibility);
    writer->Write(save->saveInfo.unk_F40);
    writer->Write(save->saveInfo.scarecrowSpawnSongSet);
    for (int i = 0; i < 128; i++) {
        writer->Write(save->saveInfo.scarecrowSpawnSong[i]);
    }
    writer->Write(save->saveInfo.bombersCaughtNum);
    for (int i = 0; i < 5; i++) {
        writer->Write(save->saveInfo.bombersCaughtOrder[i]);
    }
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            writer->Write(save->saveInfo.lotteryCodes[i][j]);
        }
    }
    for (int i = 0; i < 6; i++) {
        writer->Write(save->saveInfo.spiderHouseMaskOrder[i]);
    }
    for (int i = 0; i < 5; i++) {
        writer->Write(save->saveInfo.bomberCode[i]);
    }

    // Save.SaveInfo.HorseData
    writer->Write(save->saveInfo.horseData.sceneId);
    writer->Write(save->saveInfo.horseData.pos.x);
    writer->Write(save->saveInfo.horseData.pos.y);
    writer->Write(save->saveInfo.horseData.pos.z);
    writer->Write(save->saveInfo.horseData.yaw);

    // Checksum
    u16 heldChecksum = save->saveInfo.checksum;
    save->saveInfo.checksum = 0;
    writer->Write(Sram_CalcChecksum(save, sizeof(Save) - sizeof(ShipSaveInfo)));
    save->saveInfo.checksum = heldChecksum;
}

const std::filesystem::path savesFolderPath(Ship::Context::GetPathRelativeToAppDirectory("saves", appShortName));

void WriteCycleSave(Save* save, std::shared_ptr<Ship::BinaryWriter> writer) {
    std::vector<char> saveEndPadding(0x2000 - 0x100C, 0);
    WriteSaveToBinary(save, writer);
    writer->Write(&saveEndPadding[0], saveEndPadding.size());
    WriteSaveToBinary(save, writer);
    writer->Write(&saveEndPadding[0], saveEndPadding.size());
}

void WriteOwlSave(Save* save, std::shared_ptr<Ship::BinaryWriter> writer) {
    // Maybe eventually we should export the stored pictograph, but import doesn't look at picto data currently.
    std::vector<char> owlSavePadding(0x4000 - 0x100C);
    WriteSaveToBinary(save, writer);
    writer->Write(&owlSavePadding[0], owlSavePadding.size());
    WriteSaveToBinary(save, writer);
    writer->Write(&owlSavePadding[0], owlSavePadding.size());
}

void BinarySaveExporter(bool byteSwap) {
    auto writer = std::make_shared<Ship::BinaryWriter>();
    writer->SetEndianness(Ship::Endianness::Big);
    nlohmann::json j;
    u8 savesWritten = 0;
    // Owl saves are written after all normal saves. Store them for later.
    std::vector<std::tuple<bool, Save>> owlSaves;
    for (u8 i = 1; i < 4; i++) {
        const std::filesystem::path path = "file" + std::to_string(i) + ".json";
        int result = SaveManager_ReadSaveFile(path, j);
        if (result == 0) {
            Save newCycleSave = j["newCycleSave"]["save"];
            if (newCycleSave.shipSaveInfo.saveType == SAVETYPE_RANDO) {
                continue;
            }
            WriteCycleSave(&newCycleSave, writer);
            if (j.contains("owlSave")) {
                owlSaves.push_back({ true, (Save)j["owlSave"]["save"] });
            } else {
                owlSaves.push_back({ false, {} });
            }
            savesWritten++;
        }

        if (savesWritten == 2) {
            break;
        }
    }
    if (savesWritten == 1) {
        std::vector<char> missingSavePadding(0x8000 - writer->GetLength(), 0);
        writer->Write(&missingSavePadding[0], missingSavePadding.size());
        owlSaves.push_back({ false, {} });
    }
    for (auto& owlSave : owlSaves) {
        bool hasOwlSave = std::get<0>(owlSave);
        if (hasOwlSave) {
            Save save = std::get<1>(owlSave);
            WriteOwlSave(&save, writer);
        } else {
            std::vector<char> missingOwlSavePadding(0x8000, 0);
            writer->Write(&missingOwlSavePadding[0], missingOwlSavePadding.size());
        }
    }
    std::vector<char> endFilePadding(0x8000, 0xFF);
    writer->Write(&endFilePadding[0], endFilePadding.size());

    if (savesWritten > 0) {
        std::vector<char> vec = writer->GetStream()->ToVector();
        if (byteSwap) {
            std::vector<char> byteSwapBuffer(4);
            for (size_t i = 0; i < vec.size(); i += 4) {
                byteSwapBuffer[0] = vec[i + 3];
                byteSwapBuffer[1] = vec[i + 2];
                byteSwapBuffer[2] = vec[i + 1];
                byteSwapBuffer[3] = vec[i];
                memcpy(&vec[i], byteSwapBuffer.data(), 4);
            }
        }
        try {
            std::filesystem::path savePath = savesFolderPath / "binSave.fla";
            std::ofstream o(savePath, std::ofstream::binary);
            o.write((char*)&vec[0], vec.size());
            o.close();
            SPDLOG_INFO("Wrote {} save(s) to .fla binary", savesWritten);
            Notification::Emit({ .message = "Exported to saves path" });
        } catch (...) {
            SPDLOG_ERROR("Failed to write binary save file");
            Notification::Emit({ .message = "Failed to write export" });
        }
    } else {
        SPDLOG_INFO("No valid saves were found.");
        Notification::Emit({ .message = "No valid saves were found" });
    }
}