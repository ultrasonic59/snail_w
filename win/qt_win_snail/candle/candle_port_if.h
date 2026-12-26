#ifndef CANDLE_PORT_IF_H
#define CANDLE_PORT_IF_H

#include "cmd_sender.h"
#include <cstring>

struct CandlePortWrite
{
    CcmdSender* sender;
    qint64 operator()(const QByteArray& data) const
    {
        return sender ? sender->writeRaw(data) : -1;
    }
    qint64 operator()(const char* data, qint64 len) const
    {
        return sender ? sender->writeRaw(data, len) : -1;
    }
};

struct CandlePortRead
{
    CcmdSender* sender;
    qint64 operator()(quint8* data, qint64 max) const
    {
        if (!sender || !data || max <= 0)
            return 0;
        QByteArray chunk = sender->readRaw((int)max);
        if (chunk.isEmpty())
            return 0;
        memcpy(data, chunk.constData(), chunk.size());
        return chunk.size();
    }
};

#define SerialIf_OpenSerial(protocol, port, baud) (p_cmd_sender && p_cmd_sender->openRaw((port), (baud)))
#define SerialIf_OpenEth(ip, port) false
#define SerialIf_Close() do { if (p_cmd_sender) p_cmd_sender->closeRaw(); } while (0)
#define SerialIf_IsOpen() (p_cmd_sender && p_cmd_sender->isRawOpen())
#define SerialIf_Clear() do { if (p_cmd_sender) p_cmd_sender->clearRaw(); } while (0)
#define SerialIf_GetError() (p_cmd_sender ? p_cmd_sender->portError() : QString())
#define SerialIf_Write CandlePortWrite{p_cmd_sender}
#define SerialIf_CanReadLine() (p_cmd_sender && p_cmd_sender->canReadLineRaw())
#define SerialIf_IsDataAvailable() (p_cmd_sender ? p_cmd_sender->bytesAvailableRaw() : 0)
#define SerialIf_ReadLine() (p_cmd_sender ? p_cmd_sender->readLineRaw() : QByteArray())
#define SerialIf_Read CandlePortRead{p_cmd_sender}

#endif
