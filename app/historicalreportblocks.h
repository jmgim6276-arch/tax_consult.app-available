#ifndef HISTORICALREPORTBLOCKS_H
#define HISTORICALREPORTBLOCKS_H
// Opt-in only on the aggregate worker thread. Standalone exports retain their
// exact output, including random-call order. Nested scopes restore prior state.
namespace HistoricalReportBlocks {
inline bool& Enabled() { static thread_local bool enabled=false; return enabled; }
class Scope {
    bool previous;
public:
    explicit Scope(bool enabled=true):previous(Enabled()){Enabled()=enabled;}
    ~Scope(){Enabled()=previous;}
    Scope(const Scope&)=delete;
    Scope& operator=(const Scope&)=delete;
};
}
#endif
