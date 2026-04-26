#include "TParagraph.h"
#include "TWord.h"
#include "TLetter.h"

class TTextIterator {
private:
    TParagraph* p = nullptr;
    TWord* w      = nullptr;
    TLetter* l    = nullptr;

public:
    TTextIterator(TParagraph* _p, TWord* _w, TLetter* _l) : p(_p), w(_w), l(_l) {}

    TLetter& operator*() const { return *l; }
    TLetter* operator->() const { return l; }

    operator bool() const { return l != nullptr; }

    TParagraph* GetParagraph() const { return p; }
    TWord* GetWord() const { return w; }
    TLetter* GetLetter() const { return l; }
    
    bool operator==(const TTextIterator& other) const { return l == other.l; }
    bool operator!=(const TTextIterator& other) const { return l != other.l; }

    TTextIterator& operator++() {
        if (!l) return *this;

        if (l->next) {
            l = l->next;
            return *this;
        }

        TWord* nextW = w->next;
        while (nextW) {
            if (nextW->firstletter) {
                w = nextW;
                l = w->firstletter;
                return *this;
            }
            nextW = nextW->next;
        }

        TParagraph* nextP = p->next;
        while (nextP) {
            TWord* firstW = nextP->firstword;
            while (firstW) {
                if (firstW->firstletter) {
                    p = nextP;
                    w = firstW;
                    l = w->firstletter;
                    return *this;
                }
                firstW = firstW->next;
            }
            nextP = nextP->next;
        }

        l = nullptr;
        return *this;
    }


    TTextIterator& operator--() {
        if (!l) return *this;


        if (l->previous) {
            l = l->previous;
            return *this;
        }


        TWord* prevW = w->previous;
        while (prevW) {
            if (prevW->lastletter) {
                w = prevW;
                l = w->lastletter;
                return *this;
            }
            prevW = prevW->previous;
        }


        TParagraph* prevP = p->previous;
        while (prevP) {
            TWord* lastW = prevP->lastword;
            while (lastW) {
                if (lastW->lastletter) {
                    p = prevP;
                    w = lastW;
                    l = w->lastletter;
                    return *this;
                }
                lastW = lastW->previous;
            }
            prevP = prevP->previous;
        }

        return *this;
    }
};