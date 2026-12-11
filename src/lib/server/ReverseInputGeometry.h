/*
 * Deskflow -- mouse and keyboard sharing utility
 * SPDX-FileCopyrightText: (C) 2026 Deskflow Developers
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */

#pragma once

#include "base/DirectionTypes.h"

#include <QPoint>
#include <QRect>
#include <optional>
#include <span>

namespace deskflow::server {

// The client's exit edge faces the opposite edge on the server.
std::optional<QPoint> reverseInputEntryPoint(std::span<const QRect> displays, Direction clientEdge, QPoint point);

// An empty result means the pointer has left the server.
std::optional<QPoint>
moveReverseInputPointer(std::span<const QRect> displays, Direction clientEdge, QPoint point, QPoint delta);

} // namespace deskflow::server
