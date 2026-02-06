#include"ColByImage.h"
#include"Vector2.h"
#include"Node.h"
#include"HitBox.h"
#include"Color.h"
#include"DxLib.h"
#include<string>

// 画像から当たり判定を作成する
void ColByImage::MakeCol(const char* path,  Node* const node)
{
	// 画像のサイズを取得
	int w;
	int h;
	// 画像をロードする
	std::string textureName;
	textureName += "Resource/";
	textureName += path;
	int handle = LoadSoftImage(textureName.c_str());
	GetSoftImageSize(handle, &w, &h);

	int r, g, b, a;
	Vector2 start, end;
	bool first = false;

	// 画像の色を1ドットずつ参照して黒色の部分の角の座標を取得
	for (int i = 0; i < h; i++)
	{
		for (int j = 0; j < w; j++)
		{
			// 1ドットの色を取得
			GetPixelSoftImage(handle, j, i, &r, &g, &b, &a);

			if (GetColor(r, g, b) == Color::Black)
			{
				if (!first)
				{
					start = Vector2(j, i);
					first = true;
				}
				else
				{
					end = Vector2(j, i);
				}
			}
		}
	}
	// 実際に当たり判定を作成
	float diffX = end.x - start.x;
	float diffY = end.y - start.y;
	node->AddChild(new HitBox(
		"Wall",
		Vector2(end.x - (diffX / 2), end.y - (diffY / 2)),
		Vector2(diffX, diffY)
	));
}