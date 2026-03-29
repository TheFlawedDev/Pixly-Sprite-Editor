#ifndef TOOL_H
#define TOOL_H
#include "canvas.h"
class tool
{
public:
    tool(std::function<void(Canvas&, int x, int y)>);

    std::function<void(Canvas&, int x, int y)> affectOnpix;
};

#endif // TOOL_H
