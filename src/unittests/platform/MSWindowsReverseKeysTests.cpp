/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "MSWindowsReverseKeysTests.h"

#include "platform/MSWindowsReverseKeys.h"

void MSWindowsReverseKeysTests::heldModifiersStayLocalUntilReleased()
{
  MSWindowsReverseKeys keys;
  for (int held :
       {VK_SHIFT, VK_CONTROL, VK_MENU, VK_LSHIFT, VK_RSHIFT, VK_LCONTROL, VK_RCONTROL, VK_LMENU, VK_RMENU, VK_LWIN,
        VK_RWIN}) {
    QVERIFY(keys.begin([held](int key) { return key == held; }));
    QVERIFY(keys.keepLocal(held, false));
    QVERIFY(!keys.keepLocal('A', false));
    QVERIFY(keys.keepLocal(held, true));
    QVERIFY(!keys.keepLocal(held, false));
    QVERIFY(!keys.keepLocal(held, true));
  }
}

void MSWindowsReverseKeysTests::heldButtonsAndRegularKeysBlockSwitch()
{
  MSWindowsReverseKeys keys;
  for (int held : {VK_LBUTTON, VK_RBUTTON, VK_MBUTTON, VK_XBUTTON1, VK_XBUTTON2, VK_RETURN, int('A')}) {
    QVERIFY(!keys.begin([held](int key) { return key == held || key == VK_LCONTROL; }));
  }
}

void MSWindowsReverseKeysTests::newSessionDropsPreviousModifiers()
{
  MSWindowsReverseKeys keys;
  QVERIFY(keys.begin([](int key) { return key == VK_CONTROL || key == VK_LCONTROL || key == VK_RMENU; }));
  QVERIFY(keys.keepLocal(VK_LCONTROL, true));
  QVERIFY(!keys.keepLocal(VK_RCONTROL, false));
  QVERIFY(keys.keepLocal(VK_RMENU, false));
  QVERIFY(keys.begin([](int) { return false; }));
  QVERIFY(!keys.keepLocal(VK_RMENU, false));
}

QTEST_GUILESS_MAIN(MSWindowsReverseKeysTests)
