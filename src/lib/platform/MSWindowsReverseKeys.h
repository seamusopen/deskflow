/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "platform/MSWindowsHook.h"

#include <bitset>

class MSWindowsReverseKeys
{
public:
  bool begin(auto isDown)
  {
    m_local.reset();
    for (int key = 1; key < MSWindowsHook::kVirtualKeyCount; ++key) {
      if (!isDown(key)) {
        continue;
      }
      // Windows can retain a modifier after remote input. Leave it with its original owner.
      if (!(key >= VK_SHIFT && key <= VK_MENU) && !(key >= VK_LSHIFT && key <= VK_RMENU) && key != VK_LWIN &&
          key != VK_RWIN) {
        return false;
      }
      m_local.set(key);
    }
    return true;
  }

  bool keepLocal(DWORD key, bool up)
  {
    if (key >= m_local.size() || !m_local.test(key)) {
      return false;
    }
    if (up) {
      m_local.reset(key);
    }
    return true;
  }

private:
  std::bitset<MSWindowsHook::kVirtualKeyCount> m_local;
};
