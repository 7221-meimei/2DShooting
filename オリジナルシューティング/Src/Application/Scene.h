#pragma once

class Scene
{
private:

	// テクスチャ ・・・ 画像データ
	KdTexture charaTex;
	KdTexture backTex;
	KdTexture enemyTex;
	KdTexture bulletTex;
	KdTexture expTex;
	KdTexture clearTex;
	KdTexture startTex;
	KdTexture overTex;
	KdTexture enterTex;

	//プレイヤー(自機)の変数
	Math::Matrix charaMat;//行列...座標・回転・拡縮の管理
	float playerX;        //自機のX座標
	float playerY;
	int playerFlg;
	float playerAnimCnt;

	//背景
	Math::Matrix backMat1;
	Math::Matrix backMat2;
	float backY;

	//ロゴ
	Math::Matrix clearMat;
	Math::Matrix startMat;
	Math::Matrix overMat;
	Math::Matrix enterMat;

	//弾
	static const int bulletNum = 30;
	Math::Matrix bulletMat[bulletNum];
	float bulletX[bulletNum];
	float bulletY[bulletNum];
	int bulletFlg[bulletNum];

	//敵
	static const int enemyNum = 30;
	Math::Matrix enemyMat[enemyNum];
	float enemyX[enemyNum];
	float enemyY[enemyNum];
	int enemyFlg[enemyNum]; //敵の生存状態を管理（０，死亡	　１，生存）

	//ボス
	Math::Matrix bossMat;
	float bossX;
	float bossY;
	int  bossFlg;
	float bossSize;   //拡大率
	float bossRadius; //半径
	int bossHP;       //ボスのHP
	float bossAngle;  //角度

	//爆発
	static const int expNum = 10;
	Math::Matrix expMat[expNum];
	float expX[expNum];
	float expY[expNum];
	int expFlg[expNum];
	float expAnimCnt[expNum];  //アニメーション用

	int shotWait;     //発射待機時間

	//スコア
	int score;

	//自機のHP
	int playerHP;

public:

	// 初期設定
	void Init();

	// 解放
	void Release();

	// 更新処理
	void Update();

	// 描画処理
	void Draw2D();

	// GUI処理
	void ImGuiUpdate();

	//関数宣言後「alt+Enter」でScene.cppに関数定義を作成

	//リセット
	void Reset();

	//爆発
	void Explosion(float x, float y);

private:

	Scene() {}

public:
	static Scene& GetInstance()
	{
		static Scene instance;
		return instance;
	}
};

#define SCENE Scene::GetInstance()
