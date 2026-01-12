//
// Created by agmui on 1/12/26.
//

#ifndef JELLY_IGRAPHICSCONTEXT_H
#define JELLY_IGRAPHICSCONTEXT_H

namespace jel {

    class IGraphicsContext {
    public:
        virtual void init() = 0;
        virtual void swapBuffers() = 0;

    };

} // jel

#endif //JELLY_IGRAPHICSCONTEXT_H
