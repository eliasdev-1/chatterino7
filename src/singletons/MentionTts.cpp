// SPDX-License-Identifier: MIT
#include "singletons/MentionTts.hpp"

#include "Application.hpp"
#include "singletons/Settings.hpp"
#include "singletons/StreamerMode.hpp"

#include <QProcess>
#include <QRegularExpression>
#include <QStringList>

namespace chatterino {

void speakMentionIfNeeded(const QString &channelName, const QString &sender,
                          const QString &message, const QString &selfName)
{
#ifdef Q_OS_WIN
    if (!getSettings()->ttsReadMentions || selfName.isEmpty())
    {
        return;
    }
    if (getSettings()->isMutedChannel(channelName))
    {
        return;
    }
    if (getApp()->getStreamerMode()->isEnabled() &&
        getSettings()->streamerModeMuteMentions)
    {
        return;
    }

    const auto pattern = QRegularExpression(
        QStringLiteral(R"((^|[^\w])@?%1($|[^\w]))")
            .arg(QRegularExpression::escape(selfName)),
        QRegularExpression::CaseInsensitiveOption);
    if (!pattern.match(message).hasMatch())
    {
        return;
    }

    QString text = message;
    text.replace(QRegularExpression(QStringLiteral(R"(https?://\S+)")),
                 QStringLiteral("link"));
    text.replace(QRegularExpression(
                     QStringLiteral("@?%1").arg(
                         QRegularExpression::escape(selfName)),
                     QRegularExpression::CaseInsensitiveOption),
                 QString());
    text = text.simplified();
    if (getSettings()->ttsReadSenderName)
    {
        text = sender + QStringLiteral(" says: ") + text;
    }
    text.replace('\'', ' ').replace('"', ' ').replace('`', ' ').replace('$', ' ');

    const QString script =
        QStringLiteral(
            "Add-Type -AssemblyName System.Speech;"
            "$s=New-Object System.Speech.Synthesis.SpeechSynthesizer;"
            "$s.Rate=%1;$s.Speak('%2')")
            .arg(getSettings()->ttsRate.getValue())
            .arg(text);

    QProcess::startDetached(
        QStringLiteral("powershell.exe"),
        {QStringLiteral("-NoProfile"), QStringLiteral("-WindowStyle"),
         QStringLiteral("Hidden"), QStringLiteral("-Command"), script});
#else
    (void)channelName;
    (void)sender;
    (void)message;
    (void)selfName;
#endif
}

}  // namespace chatterino
