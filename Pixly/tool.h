#ifndef TOOL_H
#define TOOL_H
#include "canvasSnapshot.h"
class tool
{
public:
    tool(std::function<void(canvasSnapshot&, int x, int y)>);

    std::function<void(canvasSnapshot&, int x, int y)> affectOnpix;
};

#endif // TOOL_H
