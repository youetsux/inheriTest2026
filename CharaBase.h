#pragma once
#include "Vec2.h"
#include <string>

enum DIR;

class CharaBase
{
public:
    enum DIR {
        UP,
        DOWN,
        LEFT,
        RIGHT,
        NONE,
        MAX_DIR
    };
    CharaBase();
	CharaBase(std::string typeName);
    virtual ~CharaBase();//virtual‚Á‚Ä‘‚­‚Æã‘‚«‚Ì‰Â”\«

    virtual void Update();//virtual‚Á‚Ä‘‚­‚Æã‘‚«‚Ì‰Â”\«
    virtual void Draw();//virtual‚Á‚Ä‘‚­‚Æã‘‚«‚Ì‰Â”\«

    Vec2 GetPos() const { return pos_; }
    int GetX() const { return pos_.x; }
    int GetY() const { return pos_.y; }
    int GetWidth() const { return width_; }
    int GetHeight() const { return height_; }
	void SetPos(const Vec2& pos) { pos_ = pos; }
	void SetPos(float x, float y) { pos_.x = x; pos_.y = y; }
	void Dead() { isAlive_ = false; }
	bool IsAlive() const { return isAlive_; }
	std::string GetTypeName() const { return typeName_; }
	void SetTypeName(std::string name) { typeName_ = name; }
protected:
    Vec2 pos_;
    DIR  dir_;
    int width_;
    int height_;
    float speed_;
    int imageHandle_;
	bool isAlive_;
private:
    std::string typeName_;//Œ^–¼
};