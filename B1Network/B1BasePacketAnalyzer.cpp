//
// B1BasePacketAnalyzer.cpp
//
// Library: B1Network
// Package: B1Network
// Module:  B1Network
//
// Written by jmin1983@gmail.com
// Feel free to use, for any purpose.
//

#include "B1Network.h"
#include "B1Network/B1BasePacketAnalyzer.h"
#include "B1Network/B1BaseComponent.h"

using namespace BnD;

B1BasePacketAnalyzer::B1BasePacketAnalyzer(size_t defaultBufferSize)
{
    _recvdBuffer.reserve(defaultBufferSize);
}

B1BasePacketAnalyzer::~B1BasePacketAnalyzer()
{
}

bool B1BasePacketAnalyzer::analyzeData(const uint8* data, size_t size)
{
    const bool buffered = _recvdBuffer.empty() != true;
    if (buffered) {
        if (size > 0) {
            _recvdBuffer.insert(_recvdBuffer.end(), data, data + size);
        }
        data = &_recvdBuffer[0];
        size = _recvdBuffer.size();
    }
    if (size < 1 || nullptr == data) {
        B1LOG("invalid data size or empty data: size[%u]", static_cast<uint32>(size));
        assert(false);
        return false;
    }
    if (size > CONSTS_MAX_DATA_SIZE) {
        B1LOG("data size is TOO BIG: limit_size[%u], recvd_size[%u]", CONSTS_MAX_DATA_SIZE, static_cast<uint32>(size));
        assert(false);
        return false;
    }
    size_t pos = 0;     //  analyzed size of data.
    while (pos < size) {
        size_t packetPos = 0;
        auto result = implAnalyzeData((uint8*)data + pos, size - pos, &packetPos);
        if (ANALYZE_RESULT_FAIL == result) {
            B1LOG("analyze data failed: size[%u], pos[%u]", static_cast<uint32>(size), static_cast<uint32>(pos + packetPos));
            return false;
        }
        if (ANALYZE_RESULT_NOT_ENOUTH_DATA == result) {
            break;
        }
        if (packetPos < 1 || size - pos < packetPos) {
            B1LOG("invalid packet recved: size[%u], pos[%u], packet_pos[%u]", static_cast<uint32>(size), static_cast<uint32>(pos), static_cast<uint32>(packetPos));
            assert(false);
            return false;
        }
        pos += packetPos;
    }
    if (pos == size) {
        _recvdBuffer.clear();
    }
    else if (buffered) {
        _recvdBuffer.erase(_recvdBuffer.begin(), _recvdBuffer.begin() + pos);
    }
    else {
        _recvdBuffer.assign(data + pos, data + size);
    }
    return true;
}

void B1BasePacketAnalyzer::clearBuffer()
{
    _recvdBuffer.clear();
}
