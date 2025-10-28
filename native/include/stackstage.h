#pragma once
namespace ss{
    void init();
    void shutdown();
    void enter(const char* name);
    void exit();
    void mark(const char * label);
}

#define SS_FUNC(name) struct _SS_##name{ _SS_##name(){ ss::enter(#name); } ~_SS_##name(){ ss::exit(); }} _ss_##name;
#define SS_SCOPE(name) struct _SSS{ _SSS(const char* n){ ss::enter(n);} ~_SSS(){ ss::exit(); } } _sss(name);
#define SS_MARK(label) ss::mark(label)
