#include "sprite.hpp"

typedef struct
{
    int layer;
    int item;
} layeritem;

class LayerManager
{
    std::unordered_map<int, layeritem> sprites; // как старый sprites
    std::array<std::array<std::unique_ptr<Sprite>, 64>, 8> layers;

    layeritem emplace(SDL_Renderer*renderer, std::string &file, int x, int y, int w, int h, int layer = 4)
    {
        int i = 0;
        while (layers[layer][i] != nullptr)
        {
            i++;
        }

        layers[layer][i] = std::make_unique<Sprite>(renderer, file.c_str(), x, y, w, h);

        return {layer, i};
    }

    void draw(SDL_Renderer *rend, double delta_time)
    {
        if (sprites.size() > 0)
        {
            /*std::for_each(sprites.begin(), sprites.end(), [this, delta_time](auto &sprite)
                          {
                              auto p = layers[sprite.second.layer][sprite.second.item];
                              if (p->parent == nullptr)
                              {
                                  p->update(delta_time);
                                  p->draw(rend);
                              }
                              else{

                              }
                          }); */
        }
    }

};