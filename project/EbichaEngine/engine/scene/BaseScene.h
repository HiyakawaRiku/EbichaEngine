#pragma once

#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "GameObject.h"
#include "Editor.h"

class Input;

class BaseScene {
public:
    virtual ~BaseScene() = default;

    // 初期化
    virtual void Initialize() = 0;

    // 更新
    virtual void Update(Input* input) = 0;

    // 描画
    virtual void Draw() = 0;

    // 終了処理
    virtual void Finalize() = 0;

protected:
    // オブジェクトを作って Initialize を呼び、エディタに登録して、シーンのリストに入れる
    //   例：AddObject<Player>("Player", position);  → Player を作り、Initialize(position) を呼ぶ
    //       AddObject<Ground>("Ground");            → 引数なしの Initialize() を呼ぶ
    //   name を空（""）にすると、エディタには登録しない（弾のように数が多いもの向け）
    //   戻り値は「借りるだけ」のポインタ。持ち主はシーンなので delete しないこと
    //   ※ テンプレートは、使う型ごとにその場で作られるので、中身をヘッダーに書く必要がある
    template<class T, class... Args>
    T* AddObject(const std::string& name, Args&&... args) {
        auto object = std::make_unique<T>();
        object->Initialize(std::forward<Args>(args)...);   // 受け取った引数を、そのまま Initialize に渡す
        if (!name.empty()) {
            Editor::GetInstance()->Register(name, object.get());
        }

        T* result = object.get();
        // Update の途中（リストを回している最中）に追加されても壊れないように、
        // いったん「追加待ち」に入れ、次の UpdateObjects の最初でリストに合流させる
        pendingObjects_.push_back(std::move(object));
        return result;
    }

    // 追加待ちを合流 → 全員の Update → Destroy されたものを消す（エディタの登録も外す）
    void UpdateObjects(Input* input);

    // 当たり判定：当たり判定を持つもの全部の組み合わせを調べ、当たっていたら両方の OnCollision を呼ぶ
    // UpdateObjects のあと（全員が動いたあと）に呼ぶ
    // ※ ここで Destroy されたものは、次の UpdateObjects で消える
    void CheckCollisions();

    // 3D の設定 → 全員の Draw3D → 2D の設定 → 全員の Draw2D（追加した順に描く）
    void DrawObjects();

    // 間に別のものを描きたいとき用に、3D と 2D を分けて呼べるようにしておく
    void DrawObjects3D();
    void DrawObjects2D();

    // 全部消す（シーンの Finalize で、カメラなどを消す前に呼ぶ）
    void ClearObjects();

private:
    std::vector<std::unique_ptr<GameObject>> objects_;          // シーンにいるもの
    std::vector<std::unique_ptr<GameObject>> pendingObjects_;   // 次の UpdateObjects から加わるもの
};
