#include "sprite.hpp"

typedef struct
{
    int layer;
    int item;
} layeritem;

class LayerManager
{
    private:
    int n;
    std::unordered_map<int, layeritem> sprites; // как старый sprites
    std::array<std::array<std::unique_ptr<Sprite>, 64>, 8> layers;
    public:
    LayerManager(){
        int n = 0;
        
    }
    template<typename... Args>
    int emplace(Args&&... args) // 4 - слой для всех плебеев
    {
        int i = 0;
        while (layers[4][i] != nullptr)
        {
            i++;
        }

        layers[4][i] = std::make_unique<Sprite>(std::forward<Args>(args)...);
        sprites[n] = layeritem{4, i};
        
        return n++;
    }

    template<typename... Args>
    int emplace(int layer, Args&&... args)
    {
        int i = 0;
        while (layers[layer][i] != nullptr)
        {
            i++;
        }

        layers[layer][i] = std::make_unique<Sprite>(std::forward<Args>(args)...);
        sprites[n] = layeritem{layer, i};
        
        return n++;
    }

    int size(){
        return n;
    }


    Sprite* operator[](int i) const   {
        auto p = sprites.at(i);
        return layers[p.layer][p.item].get();
    } 

    void erase(int i){
        auto it = sprites.find(i);
        if (it == sprites.end()) return;
        layeritem p = it->second;
        layers[p.layer][p.item].reset();
        sprites.erase(it);
    }

    void clear(){
        sprites.clear();

        for (auto& layer : layers)
            for (auto& sprite : layer)
                sprite.reset();

        n = 0;
    }


    void draw(SDL_Renderer *rend, double delta_time)
    {
        if (sprites.size() > 0)
        {
            std::for_each(sprites.begin(), sprites.end(), [this, rend, delta_time](auto &sprite)
                          {
            
                              if (layers[sprite.second.layer][sprite.second.item]->parent == nullptr)
                              {
                                  layers[sprite.second.layer][sprite.second.item]->update(delta_time);
                                  layers[sprite.second.layer][sprite.second.item]->draw(rend);
                              }
                              else{

                              }
                          }); 
        }
    }

    void write_yourself(FILE* ptr){
        int rn = 0;
        for(auto &it : sprites){
            layeritem p = it.second;
            if (layers[p.layer][p.item] != nullptr){
                rn++;
            }
        }
        fwrite(&rn, sizeof(int), 1, ptr);
        for(auto &it : sprites){
            layeritem p = it.second;
            if (layers[p.layer][p.item] != nullptr){
                fwrite(&(it.first), sizeof(int), 1, ptr);
                fwrite(&(p), sizeof(layeritem), 1, ptr);
                layers[p.layer][p.item]->write_yourself(ptr);
            }
        }
    }

    void read_yourself(FILE* ptr, SDL_Renderer* rend){
        this->clear();
        int rn; fread(&rn, sizeof(int), 1, ptr);
        n=0;
        for(int i=0; i<rn ;i++){
            int nu; layeritem p;
            fread(&nu, sizeof(int), 1, ptr);
            fread(&p, sizeof(layeritem), 1, ptr);
            sprites[nu] = p;
            layers[p.layer][p.item] = std::make_unique<Sprite>();
            layers[p.layer][p.item]->read_yourself(ptr, rend);
            if (nu+1 > n)n = nu+1;
        }

    }



};