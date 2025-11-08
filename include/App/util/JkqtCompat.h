// include/App/util/JkqtCompat.h (C++17-safe)
#pragma once
#include <vector>
#include <QString>
#include <JKQTPlotter.h>
#include <graphs/jkqtpscatter.h>

namespace jkqt_compat {

    // -- Core plotter
    inline auto* core(JKQTPlotter* p) {
        return p ? p->getPlotter() : nullptr;
    }

    // -- Refresh (handles updatePlot/redrawPlot)
    inline void refresh(JKQTPlotter* p) {
#if defined(_MSC_VER)
        if (p) p->redrawPlot();
#else
        if (p) p->updatePlot();
#endif
    }

    // -- Legend (key) helpers
    inline void setLegendVisible(JKQTPlotter* p, bool on) {
        if (auto* c = core(p)) c->setShowKey(on);
    }
    inline void setLegendPosition(JKQTPlotter* p, JKQTPKeyPositions pos) {
        if (auto* c = core(p)) c->setKeyPosition(JKQTPKeyPosition(pos));
    }

    // -- Datastore helpers
    template<class DS>
    inline auto addColumn(DS* ds, const std::vector<double>& vec, const char* name) {
        return ds->addCopiedColumn(vec, name);
    }

    // -- Title helper
    inline void setSeriesTitle(JKQTPXYScatterGraph* g, const QString& title) {
        if (g) g->setTitle(title);
    }

    // -- Symbol compatibility
    enum class CompatSymbol { Circle, Square, Triangle, Cross };

    inline void setSymbol(JKQTPXYScatterGraph* g, CompatSymbol s) {
        if (!g) return;
        switch (s) {
        case CompatSymbol::Circle:   g->setSymbolType(JKQTPGraphSymbols::JKQTPCircle); break;
        case CompatSymbol::Square:   g->setSymbolType(JKQTPGraphSymbols::JKQTPRect); break;
        case CompatSymbol::Triangle: g->setSymbolType(JKQTPGraphSymbols::JKQTPTriangle); break;
        case CompatSymbol::Cross:    g->setSymbolType(JKQTPGraphSymbols::JKQTPCross); break;
        }
    }

} // namespace jkqt_compat
