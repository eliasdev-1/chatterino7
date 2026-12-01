// SPDX-License-Identifier: MIT
#pragma once

#include <QString>

namespace chatterino {

/// Reads a message out loud (Windows SAPI) if it mentions `selfName`.
void speakMentionIfNeeded(const QString &channelName, const QString &sender,
                          const QString &message, const QString &selfName);

}  // namespace chatterino
