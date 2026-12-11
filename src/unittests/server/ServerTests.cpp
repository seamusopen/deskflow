/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2025 Chris Rizzitello <sithlord48@gmail.com>
 * SPDX-FileCopyrightText: (C) 2014 - 2016 Synergy App Ltd
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#include "ServerTests.h"

#include "server/ReverseInputGeometry.h"
#include "server/Server.h"

#include <array>

namespace {

const std::array s_macDisplays{QRect(0, 0, 1280, 832), QRect(-1669, -1440, 3440, 1440)};

} // namespace

void ServerTests::SwitchToComputerInfo_alloc_computer()
{
  auto actual = new Server::SwitchToComputerInfo("test");
  QCOMPARE(actual->m_computer, "test");
  delete actual;
}

void ServerTests::KeyboardBroadcastInfo_alloc_stateAndComputers()
{
  auto info = new Server::KeyboardBroadcastInfo(Server::KeyboardBroadcastInfo::State::kOn, "test");
  QCOMPARE(info->m_state, Server::KeyboardBroadcastInfo::State::kOn);
  QCOMPARE(info->m_computers, "test");
  delete info;
}

void ServerTests::reverseInputEntersOnPhysicalEdge()
{
  using deskflow::server::reverseInputEntryPoint;
  QCOMPARE(reverseInputEntryPoint(s_macDisplays, Direction::Left, {0, 416}).value(), QPoint(1279, 416));
  QCOMPARE(reverseInputEntryPoint(s_macDisplays, Direction::Left, {0, -300}).value(), QPoint(1770, -300));
  QCOMPARE(reverseInputEntryPoint(s_macDisplays, Direction::Top, {640, 0}).value(), QPoint(640, 831));
  QCOMPARE(reverseInputEntryPoint(s_macDisplays, Direction::Top, {1700, 0}).value(), QPoint(1700, -1));
  QVERIFY(!reverseInputEntryPoint({}, Direction::Left, {0, 416}));
}

void ServerTests::reverseInputReturnsAtPhysicalEdge()
{
  using deskflow::server::moveReverseInputPointer;
  QCOMPARE(moveReverseInputPointer(s_macDisplays, Direction::Left, {1278, 416}, {1, 0}).value(), QPoint(1279, 416));
  QVERIFY(!moveReverseInputPointer(s_macDisplays, Direction::Left, {1279, 416}, {1, 0}));
  QVERIFY(!moveReverseInputPointer(s_macDisplays, Direction::Left, {1770, -300}, {1, 0}));
  QVERIFY(!moveReverseInputPointer(s_macDisplays, Direction::Top, {640, 831}, {0, 1}));
}

void ServerTests::reverseInputClampsAtDisplayGaps()
{
  using deskflow::server::moveReverseInputPointer;
  const auto intoGap = moveReverseInputPointer(s_macDisplays, Direction::Left, {1700, -1}, {1, 2});
  QCOMPARE(intoGap.value(), QPoint(1701, -1));
  QCOMPARE(moveReverseInputPointer(s_macDisplays, Direction::Left, intoGap.value(), {-1, 0}).value(), QPoint(1700, -1));
  QCOMPARE(moveReverseInputPointer(s_macDisplays, Direction::Left, {100, -1}, {0, 2}).value(), QPoint(100, 1));
}

QTEST_MAIN(ServerTests)
