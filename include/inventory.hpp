#pragma once

#include "input.hpp"
#include "itemtable.hpp"
#include "tools/pngloader.hpp"
#include <iostream>
#include <string>
struct Slot {
  Item item;
  int count;
};

struct INV {
  Slot inv[20];

  bool add_item(Items i, int count) {
    Item itm = itemdata[i];
    if (itm.type == I_NULL || count <= 0)
      return false;

    // 1. Сначала докладываем в уже существующие неполные стаки этого предмета
    for (int i = 0; i < 20; i++) {
      if (inv[i].item.type == itm.type && inv[i].count < itm.max_count) {
        int can = itm.max_count - inv[i].count;
        if (count <= can) {
          inv[i].count += count;
          return true;
        } else {
          inv[i].count = itm.max_count;
          count -= can;
        }
      }
    }

    // 2. Если остались предметы — раскладываем по пустым слотам
    for (int i = 0; i < 20; i++) {
      if (inv[i].item.type == I_NULL) {
        inv[i].item =
            itm; // сразу сохраняем весь предмет (тип, текстуру, max_count)
        if (count <= itm.max_count) {
          inv[i].count = count;
          return true;
        } else {
          inv[i].count = itm.max_count;
          count -= itm.max_count;
        }
      }
    }

    return false; // места не хватило (часть предметов могла влезть, остаток не
                  // поместился)
  };

  void swap(int first_slot, int second_slot) {
    Slot temp = inv[first_slot];
    inv[first_slot] = inv[second_slot];
    inv[second_slot] = temp;
  };
  void cout_inv() {
    for (int i = 0; i < 20; i++) {
      std::cout << inv[i].item.name << ": " << inv[i].count << "\n";
    }
  }
};
inline INV inventory;

struct InventoryUI {
  static constexpr int COLS = 4;
  static constexpr int ROWS = 4;
  static constexpr int VISIBLE_SLOTS = COLS * ROWS;
  static constexpr float SLOT_SIZE = 48.0f;
  static constexpr float SLOT_GAP = 6.0f;
  static constexpr float PANEL_PAD = 14.0f;
  static constexpr float TITLE_H = 20.0f;

  SDL_Texture *slotTex = nullptr;
  int selectedSlot = -1;
  std::string errorMsg;
  float errorTimer = 0.0f;
};

inline InventoryUI invUI;

inline void SetInventoryUI(SDL_Renderer *r) {
  invUI.slotTex = LoadPNGToTexture("assets/textures/slot.png", r);
  if (!itemdata[I_LOG].texture)
    itemdata[I_LOG].texture = LoadPNGToTexture("assets/textures/log.png", r);
}

inline void ClearInventoryUI() {
  if (invUI.slotTex) {
    SDL_DestroyTexture(invUI.slotTex);
    invUI.slotTex = nullptr;
  }
  if (itemdata[I_LOG].texture) {
    SDL_DestroyTexture(itemdata[I_LOG].texture);
    itemdata[I_LOG].texture = nullptr;
  }
}

inline void getInvLayout(SDL_Renderer *r, float &panelX, float &panelY,
                         float &panelW, float &panelH, float &gridX,
                         float &gridY) {
  int rw = 800;
  int rh = 600;
  if (r)
    SDL_GetCurrentRenderOutputSize(r, &rw, &rh);

  float gridW = InventoryUI::COLS * InventoryUI::SLOT_SIZE +
                (InventoryUI::COLS - 1) * InventoryUI::SLOT_GAP;
  float gridH = InventoryUI::ROWS * InventoryUI::SLOT_SIZE +
                (InventoryUI::ROWS - 1) * InventoryUI::SLOT_GAP;

  panelW = gridW + InventoryUI::PANEL_PAD * 2.0f;
  panelH = gridH + InventoryUI::PANEL_PAD * 2.0f + InventoryUI::TITLE_H;
  panelX = ((float)rw - panelW) * 0.5f;
  panelY = ((float)rh - panelH) * 0.5f;
  gridX = panelX + InventoryUI::PANEL_PAD;
  gridY = panelY + InventoryUI::PANEL_PAD + InventoryUI::TITLE_H;
}

inline int getSlotAtPoint(float mx, float my, float gridX, float gridY) {
  for (int row = 0; row < InventoryUI::ROWS; row++) {
    for (int col = 0; col < InventoryUI::COLS; col++) {
      float sx = gridX + col * (InventoryUI::SLOT_SIZE + InventoryUI::SLOT_GAP);
      float sy = gridY + row * (InventoryUI::SLOT_SIZE + InventoryUI::SLOT_GAP);
      if (mx >= sx && mx < sx + InventoryUI::SLOT_SIZE && my >= sy &&
          my < sy + InventoryUI::SLOT_SIZE) {
        return row * InventoryUI::COLS + col;
      }
    }
  }
  return -1;
}

inline void UpdateInventoryUI(SDL_Renderer *r, float dt) {
  if (!input.OpenINV) {
    invUI.selectedSlot = -1;
    invUI.errorMsg.clear();
    invUI.errorTimer = 0.0f;
    input.invClicked = false;
    return;
  }

  if (invUI.errorTimer > 0.0f) {
    invUI.errorTimer -= dt;
    if (invUI.errorTimer <= 0.0f) {
      invUI.errorTimer = 0.0f;
      invUI.errorMsg.clear();
    }
  }

  if (!input.invClicked)
    return;
  input.invClicked = false;

  float panelX, panelY, panelW, panelH, gridX, gridY;
  getInvLayout(r, panelX, panelY, panelW, panelH, gridX, gridY);

  int clicked = getSlotAtPoint(input.invClickX, input.invClickY, gridX, gridY);
  if (clicked < 0 || clicked >= InventoryUI::VISIBLE_SLOTS) {
    invUI.selectedSlot = -1;
    invUI.errorMsg = "Error: clicked outside slot!";
    invUI.errorTimer = 2.5f;
    return;
  }

  invUI.errorMsg.clear();
  invUI.errorTimer = 0.0f;

  if (invUI.selectedSlot == -1) {
    if (inventory.inv[clicked].item.type != I_NULL &&
        inventory.inv[clicked].count > 0) {
      invUI.selectedSlot = clicked;
    }
  } else {
    inventory.swap(invUI.selectedSlot, clicked);
    invUI.selectedSlot = -1;
  }
}

inline void DrawInventoryUI(SDL_Renderer *r) {
  if (!input.OpenINV)
    return;

  int rw = 800;
  int rh = 600;
  SDL_GetCurrentRenderOutputSize(r, &rw, &rh);

  float panelX, panelY, panelW, panelH, gridX, gridY;
  getInvLayout(r, panelX, panelY, panelW, panelH, gridX, gridY);

  SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);

  // Лёгкое затемнение фона
  SDL_FRect dim = {0.0f, 0.0f, (float)rw, (float)rh};
  SDL_SetRenderDrawColor(r, 0, 0, 0, 95);
  SDL_RenderFillRect(r, &dim);

  // Рамка и фон окна инвентаря
  SDL_FRect panel = {panelX, panelY, panelW, panelH};
  SDL_SetRenderDrawColor(r, 32, 28, 44, 238);
  SDL_RenderFillRect(r, &panel);
  SDL_SetRenderDrawColor(r, 128, 110, 124, 255);
  SDL_RenderRect(r, &panel);

  // Заголовок окна
  const float charSize = (float)SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
  const char *title = "INVENTORY";
  float titleW = 9.0f * charSize;
  SDL_SetRenderDrawColor(r, 240, 232, 220, 255);
  SDL_RenderDebugText(r, panelX + (panelW - titleW) * 0.5f,
                      panelY + InventoryUI::PANEL_PAD * 0.7f, title);

  float mouseX = -1.0f;
  float mouseY = -1.0f;
  SDL_GetMouseState(&mouseX, &mouseY);
  int hovered = getSlotAtPoint(mouseX, mouseY, gridX, gridY);

  // 16 слотов (4x4)
  for (int row = 0; row < InventoryUI::ROWS; row++) {
    for (int col = 0; col < InventoryUI::COLS; col++) {
      int idx = row * InventoryUI::COLS + col;
      float sx = gridX + col * (InventoryUI::SLOT_SIZE + InventoryUI::SLOT_GAP);
      float sy = gridY + row * (InventoryUI::SLOT_SIZE + InventoryUI::SLOT_GAP);
      SDL_FRect slotRect = {sx, sy, InventoryUI::SLOT_SIZE,
                            InventoryUI::SLOT_SIZE};

      if (invUI.slotTex) {
        SDL_RenderTexture(r, invUI.slotTex, nullptr, &slotRect);
      } else {
        SDL_SetRenderDrawColor(r, 54, 48, 66, 255);
        SDL_RenderFillRect(r, &slotRect);
      }

      // Подсветка выбранного или наведённого слота
      if (idx == invUI.selectedSlot) {
        SDL_SetRenderDrawColor(r, 246, 204, 82, 255);
        SDL_RenderRect(r, &slotRect);
        SDL_FRect inner = {sx + 1.0f, sy + 1.0f, InventoryUI::SLOT_SIZE - 2.0f,
                           InventoryUI::SLOT_SIZE - 2.0f};
        SDL_RenderRect(r, &inner);
      } else if (idx == hovered) {
        SDL_SetRenderDrawColor(r, 220, 220, 240, 180);
        SDL_RenderRect(r, &slotRect);
      }

      // Иконка и количество предмета в слоте
      const Slot &slot = inventory.inv[idx];
      if (slot.item.type != I_NULL && slot.count > 0 &&
          idx != invUI.selectedSlot) {
        SDL_Texture *icon = slot.item.texture;
        if (!icon)
          icon = itemdata[slot.item.type].texture;
        if (icon) {
          SDL_FRect iconRect = {sx + 8.0f, sy + 8.0f, 32.0f, 32.0f};
          SDL_RenderTexture(r, icon, nullptr, &iconRect);
        }
        std::string cnt = std::to_string(slot.count);
        float cw = (float)cnt.size() * charSize;
        float cx = sx + InventoryUI::SLOT_SIZE - cw - 6.0f;
        float cy = sy + InventoryUI::SLOT_SIZE - charSize - 6.0f;
        SDL_SetRenderDrawColor(r, 20, 18, 28, 255);
        SDL_RenderDebugText(r, cx + 1.0f, cy + 1.0f, cnt.c_str());
        SDL_SetRenderDrawColor(r, 255, 255, 255, 255);
        SDL_RenderDebugText(r, cx, cy, cnt.c_str());
      }
    }
  }

  // Перетаскиваемый предмет под курсором
  if (invUI.selectedSlot >= 0 &&
      invUI.selectedSlot < InventoryUI::VISIBLE_SLOTS) {
    const Slot &dragSlot = inventory.inv[invUI.selectedSlot];
    if (dragSlot.item.type != I_NULL && dragSlot.count > 0) {
      SDL_Texture *icon = dragSlot.item.texture;
      if (!icon)
        icon = itemdata[dragSlot.item.type].texture;
      if (icon) {
        SDL_FRect dragRect = {mouseX - 16.0f, mouseY - 16.0f, 32.0f, 32.0f};
        SDL_RenderTexture(r, icon, nullptr, &dragRect);
      }
      std::string cnt = std::to_string(dragSlot.count);
      SDL_SetRenderDrawColor(r, 20, 18, 28, 255);
      SDL_RenderDebugText(r, mouseX + 5.0f, mouseY + 9.0f, cnt.c_str());
      SDL_SetRenderDrawColor(r, 255, 240, 180, 255);
      SDL_RenderDebugText(r, mouseX + 4.0f, mouseY + 8.0f, cnt.c_str());
    }
  }

  // Красный текст ошибки под окном инвентаря при клике мимо слотов
  if (!invUI.errorMsg.empty()) {
    float errW = (float)invUI.errorMsg.size() * charSize;
    float errX = panelX + (panelW - errW) * 0.5f;
    float errY = panelY + panelH + 10.0f;
    SDL_FRect errBg = {errX - 6.0f, errY - 3.0f, errW + 12.0f, charSize + 6.0f};
    SDL_SetRenderDrawColor(r, 40, 12, 16, 220);
    SDL_RenderFillRect(r, &errBg);
    SDL_SetRenderDrawColor(r, 255, 76, 76, 255);
    SDL_RenderDebugText(r, errX, errY, invUI.errorMsg.c_str());
  }
}
