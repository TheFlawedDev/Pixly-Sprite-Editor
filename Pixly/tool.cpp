#include "tool.h"

std::function<void(canvasSnapshot&, int x, int y)> affectOnPix;

tool::tool(std::function<void(canvasSnapshot&, int x, int y)> newAffect) {
    affectOnPix = newAffect;
}
