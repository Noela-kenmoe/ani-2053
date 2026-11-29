#pragma once
#include <string> 
#if defined(__has_include)
#  if __has_include("NKCore/NkTypes.h")
#    include "NKCore/NkTypes.h"
#  endif
#  if __has_include("NKContainers/NkString.h")
#    include "NKContainers/NkString.h"
#  endif
#endif

namespace nkref {

#if !defined(NKREF_HAS_ENGINE_FLOAT32)
using float32 = float ;
#endif

#if !defined(NKREF_HAS_ENGINE_NKSTRING)
class NkString {
public :
    NkString() = default ;
    NkString(const char* s) : data_(s ? s : "" ) {}
    NkString(const std::string& s) : data_(s) {}

    bool Empty() const { return data_.empty() ; }
    const char* CStr() const { return data_.c_str() ; }
    const std::string& Str() const { return data_ ; }

    NkString operator+(const char* rhs) const {
        return NkString(data_ + (rhs ? rhs : "" )) ;
    }

    bool operator==(const NkString& rhs) const { return data_ == rhs.data_ ; }
    bool operator !=(const NkString& rhs) const { return data_ != rhs.data_ ; }

private :
    std::string data_ ;
} ;
#endif

class NkRefAutosave {
public :
    explicit NkRefAutosave(float32 intervalSeconds)
        : interval_(intervalSeconds > 0.0f ? intervalSeconds : 0.0f),
          elapsed_(0.0f),
          dirty_(false) {}

    void Touch() {
        dirty_ = true ;
    }

    bool Tick(float32 dt) {
        if (dt > 0.0f) {
            elapsed_ += dt ;
        }
        if (dirty_ && elapsed_ >= interval_) {
            return true ;
        }
        return false ;
    }

    void Saved() {
        dirty_ = false ;
        elapsed_ = 0.0f ;
    }

    static NkString BackupPath(const NkString& docPath) {
        if (docPath.Empty()) {
            return NkString("planche-sans-nom.nkref.auto") ;
        }
        return NkString(docPath.Str() + ".auto ") ;
    }

private :
    float32 interval_ ;
    float32 elapsed_ ;
    bool dirty_ ;
} ;

}  



