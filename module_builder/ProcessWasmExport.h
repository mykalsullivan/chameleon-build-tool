//
// Created by msullivan on 2/14/26.
//

#pragma once
#include <cstdint>
#include <type_traits>
#include <Chameleon/Process.h>

#define EXPORT_CHAMELEON_PROCESS(CLASSNAME)                                                                             \
static_assert(std::is_base_of<IProcess, CLASSNAME>::value,                                                        \
                #CLASSNAME " must derive from IEngineProcess");                                                         \
extern "C"                                                                                                              \
{                                                                                                                       \
    static CLASSNAME &instance()                                                                                        \
    {                                                                                                                   \
        static CLASSNAME instance;                                                                                      \
        return instance;                                                                                                \
    }                                                                                                                   \
                                                                                                                        \
    void process_init(const char *config, uint32_t configLen)                                                           \
    {                                                                                                                   \
        instance().init(config, configLen);                                                                             \
    }                                                                                                                   \
                                                                                                                        \
    void process_start()                                                                                                \
    {                                                                                                                   \
        instance().start();                                                                                             \
    }                                                                                                                   \
                                                                                                                        \
    void process_stop()                                                                                                 \
    {                                                                                                                   \
        instance().destroy();                                                                                           \
    }                                                                                                                   \
                                                                                                                        \
    void process_destroy()                                                                                              \
    {                                                                                                                   \
        instance().destroy();                                                                                           \
    }                                                                                                                   \
                                                                                                                        \
    void process_setMessageCallback(MessageCallback callback)                                                           \
    {                                                                                                                   \
        instance().setMessageCallback(callback);                                                                        \
    }                                                                                                                   \
                                                                                                                        \
    void process_sendProcessMessage(const uint32_t type, const uint32_t payloadLen, const uint8_t *payload)        		\
    {                                                                                                                   \
        instance().sendProcessMessage(type, payloadLen, payload);                                                       \
    }                                                                                                                   \
                                                                                                                        \
    void process_receiveHostMessage(const uint32_t type, const uint32_t payloadLen, const uint8_t *payload)     		\
    {                                                                                                                   \
        instance().receiveHostMessage(type, payloadLen, payload);                                                       \
    }                                                                                                                   \
}