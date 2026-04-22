#include "main.h"
#include "Scene.h"

//半角英数字を使用して書く
//コメントは順にスラッシュ二つ

//１秒間に６０回繰り返される(60fps)
void Scene::Draw2D()
{
	//先に書いたものから描画される

	//背景の描画(1枚目）
	SHADER.m_spriteShader.SetMatrix(backMat1);
	SHADER.m_spriteShader.DrawTex(&backTex,Math::Rectangle{0,0,1920,1080},1.0f);

	//背景（２枚目）
	SHADER.m_spriteShader.SetMatrix(backMat2);
	SHADER.m_spriteShader.DrawTex(&backTex, Math::Rectangle{ 0,0,1920,1080 }, 1.0f);

	

	//自機の描画
	if (playerFlg == 1)
	{
		//①移動行列のセット
		SHADER.m_spriteShader.SetMatrix(charaMat);
		//②描画！
		SHADER.m_spriteShader.DrawTex(&charaTex, Math::Rectangle{(int)playerAnimCnt *  64, 0, 64, 64 }, 1.0f);
	}

	//ゲームスタートの表示
	if (score == 0)
	{
		SHADER.m_spriteShader.SetMatrix(startMat);
		SHADER.m_spriteShader.DrawTex(&startTex, Math::Rectangle{ 0,0,789,118 }, 1.0f);
	}

	//ゲームクリアの表示
	if (score >= 10000)
	{
		for (int e = 0; e < enemyNum; e++)
		{
			enemyFlg[e] = 0;
			bossFlg = 0;
			SHADER.m_spriteShader.SetMatrix(clearMat);
			SHADER.m_spriteShader.DrawTex(&clearTex, Math::Rectangle{ 0,0,473,74 }, 1.0f);
		}
	}

	//ゲームオーバーの表示
	if (playerFlg == 0)
	{
		SHADER.m_spriteShader.SetMatrix(overMat);
		SHADER.m_spriteShader.DrawTex(&overTex, Math::Rectangle{ 0,0,665,  157 }, 1.0f);
	}

	//敵
	for (int e = 0; e < enemyNum; e++)
	{
		if (enemyFlg[e] == 1)
		{
			SHADER.m_spriteShader.SetMatrix(enemyMat[e]);
			SHADER.m_spriteShader.DrawTex(&enemyTex, { 0, 0, 64, 64 }, 1.0f);
		}
	}

	//弾
	for (int bu = 0; bu < bulletNum; bu++)
	{
		if (bulletFlg[bu] == 1)
		{
			SHADER.m_spriteShader.SetMatrix(bulletMat[bu]);
			SHADER.m_spriteShader.DrawTex(&bulletTex, Math::Rectangle{ 0, 0, 16, 16 }, 1.0f);
		}
	}

	//爆発
	for (int ex = 0; ex < expNum; ex++)
	{
		if (expFlg[ex] == 1)
		{
			SHADER.m_spriteShader.SetMatrix(expMat[ex]);
			SHADER.m_spriteShader.DrawTex(&expTex, Math::Rectangle{ (int)expAnimCnt[ex] * 64,0,64,64 }, 1.0f);
		}
	}
	

	//ボス
	if (bossFlg == 1)
	{
		SHADER.m_spriteShader.SetMatrix(bossMat);
		SHADER.m_spriteShader.DrawTex(&enemyTex, Math::Rectangle{ 0,0,64,64 }, 1.0f);
	}
	//この下にDrawStringを書く===============================================================
	
	//①文字列格納用の配列作成
	char text[200];

	//②" "内の文字列をtextに格納
	sprintf_s(text, sizeof(text), "%d", score);

	//③textの中身を描画
	SHADER.m_spriteShader.DrawString(-640, 360, text, Math::Vector4(1, 1, 0, 1));

	for (int e = 0; e < enemyNum; e++)
	{
		if (enemyFlg[e] == 1)//敵が生きていたら
		{
			if (playerFlg == 1);
			{
				//自機との当たり判定
				float a = enemyX[e] - playerX;    //底辺(X座標の差で求める)
				float b = enemyY[e] - playerY;    //高さ(Y座標の差で求める)
				float c = sqrt(a * a + b * b);    //斜辺(sqrt → ルート)

				if (c < 64)                       //自機と敵が当たっていたら(半径+半径)
				{

					playerHP -= 1;
					
					SHADER.m_spriteShader.DrawString(enemyX[e], enemyY[e], "ざまぁ", Math::Vector4(1, 1, 0, 1));

					//爆発発生
					Explosion(playerX, playerY);
				}
			}
		}
	}
}

//１秒間に６０回繰り返される(60fps)
void Scene::Update()
{
	if (playerFlg == 1)
	{
		if (GetAsyncKeyState(VK_RIGHT) & 0x8000 && playerX < 608)
		{
			playerX += 15;
		}

		if (GetAsyncKeyState(VK_LEFT) & 0x8000 && playerX > -608)
		{
			playerX -= 15;
		}

		if (GetAsyncKeyState(VK_UP) & 0x8000 && playerY < 328)
		{
			playerY += 15;
		}

		if (GetAsyncKeyState(VK_DOWN) & 0x8000 && playerY > -328)
		{
			playerY -= 15;
		}

		//スペースキー押して弾発射
		if (GetAsyncKeyState(VK_SPACE) & 0x8000)
		{

			//待機時間が０の場合
			if (shotWait == 0) {



				for (int bu = 0; bu < bulletNum; bu++)
				{

					if (bulletFlg[bu] == 0)
					{
						bulletFlg[bu] = 1;
						//弾の座標を自機の座標にセット
						bulletX[bu] = playerX;
						bulletY[bu] = playerY;

						//②の処理
						shotWait = 10;//待機時間10フレーム

						break;//１発「発射状態」にしたら繰り返しを抜ける
					}
				}
			}
		}
		//自機アニメーション
		playerAnimCnt +=0.1f;
		if (playerAnimCnt >= 4)
		{
			playerAnimCnt = 0;
		}
	}
	//敵のスクロール処理
	for (int e = 0; e < enemyNum; e++)
	{
		if (enemyFlg[e] == 1)//敵が生きていたら
		{
			enemyY[e] -= 3;
			//enemyY[e] = rand() % 360 + 360;
			////下端に到達したら上から再出現
			if (enemyY[e] < -360 - 64)
			{
				//enemyX[e] = 360 + 360;
				enemyY[e] = rand() % 360 + 360;
			}

			if (playerFlg == 1);
			{
				//自機との当たり判定
				float a = enemyX[e] - playerX;    //底辺(X座標の差で求める)
				float b = enemyY[e] - playerY;    //高さ(Y座標の差で求める)
				float c = sqrt(a * a + b * b);    //斜辺(sqrt → ルート)

				if (c < 64)                       //自機と敵が当たっていたら(半径+半径)
				{
					
					playerHP -= 1;

					//爆発発生
					Explosion(playerX, playerY);
				}
			}
		}
	}

	////敵を2%の確率で復活させる
	//if (rand() % 100 + 1 <=)//１～１００のうち１か２
	//{
	//	for (int e = 0; e < enemyNum; e++)
	//	{
	//		if (enemyFlg[e] == 0)
	//		{
	//			enemyFlg[e] == 1;
	//			enemyX[e] = rand() % (1280 + 1 - 64) - (640 - 32);
	//			//enemyY[e] = 360 + 32;
	//			enemyY[e] = rand() % 360 + 32;
	//			//一体だけ復活
	//			break;
	//		}
	//	}
	//}

	//敵を復活させる
	//for (int e = 0; e < enemyNum; e++)
	//{
	//	if (enemyFlg[e] == 0)
	//	{
	//		enemyFlg[e] == 1;
	//		enemyX[e] = rand() % (1280 + 1 - 64) - (640 - 32);
	//		//enemyY[e] = 360 + 32;
	//		enemyY[e] = rand() % 360 + 32;
	//	}
	//}


	//弾発射後の処理
	for (int bu = 0; bu < bulletNum; bu++)
	{
		if (bulletFlg[bu] == 1)
		{
			bulletY[bu] += 15;

			//弾が画面から出たら未発射状態に戻す
			if (bulletY[bu] > 360 + 8)
			{
				bulletFlg[bu] = 0;
			}
			//敵と弾の当たり判定
			for (int e = 0; e < enemyNum; e++)
			{
				//敵が生存しているか
				if (enemyFlg[e] == 1)
				{
					float a = enemyX[e] - bulletX[bu];
					float b = enemyY[e] - bulletY[bu];
					float c = sqrt(a * a + b * b);

					if (c < 40)
					{
						enemyFlg[e] = 0;
						bulletFlg[bu] = 0;

						//スコア加算
						score += 100;

						//爆発発生！
						Explosion(enemyX[e], enemyY[e]);   //発生させる座標を引数で渡す

						enemyFlg[e] = 1;
						enemyX[e] = rand() % (1280 + 1 - 64) - (640 - 32);
						enemyY[e] = rand() % 360 + 32;

						break;
					}
				}
			}

			//ボスと弾の当たり判定
			if (bossFlg == 1)
			{
				//距離判定
				float a = bossX - bulletX[bu];
				float b = bossY - bulletY[bu];
				float c = sqrt(a * a + b * b);
				if (c <  + bossRadius)
				{
					bossHP -= 1;

					Explosion(bulletX[bu], bulletY[bu]);

					bulletFlg[bu] = 0;
					
				}
			}

		}
	}  

	//発射待機時間
	shotWait--;
	if (shotWait < 0)
	{
		shotWait = 0;
	}

	//爆発アニメーション
	for (int ex = 0; ex < expNum; ex++)
	{
		if (expFlg[ex] == 1)
		{
			expAnimCnt[ex] += 0.4f;//アニメーションを次のコマへ進める

			//アニメーション終了チェック
			if (expAnimCnt[ex] >= 8)
			{
				expFlg[ex] = 0;
			}
		}
	}
	//リセット
	Reset();
	//背景のスクロール処理
	backY -= 3;

	if (backY < -720)
	{
		backY = 0;
	}

	//↓Updateの最後に行列作成↓↓
	charaMat = Math::Matrix::CreateTranslation(playerX, playerY, 0);

	//背景
	backMat1 = Math::Matrix::CreateTranslation(0, backY, 0);
	backMat2 = Math::Matrix::CreateTranslation(0, backY + 720, 0);

	//敵

	for (int e = 0; e < enemyNum; e++)
	{
		enemyMat[e] = Math::Matrix::CreateTranslation(enemyX[e], enemyY[e], 0);
	}
	for (int bu = 0; bu < bulletNum; bu++)
	{
		bulletMat[bu] = Math::Matrix::CreateTranslation(bulletX[bu], bulletY[bu], 0);
	}

	//ボス
	if (score >= 5000&&bossHP>0)
	{
		bossFlg = 1;    //出現！！
	}

	if (bossFlg == 1)
	{
		bossY -= 5;

		if (bossY < -360 - 64)
		{
			bossX = rand() % 640;
			bossY =  rand()%360 + 64;
		}

		//回転させる
		bossAngle += 1;
		if (bossAngle >= 360)
		{
			//一周したら360度の戻す
			bossAngle -= 360;
		}

		//ボスHPが０になったら
		if (bossHP == 0)
		{
			//ボスを倒す
			bossFlg = 0;

			//ボスの座標に爆発
			Explosion(bossX, bossY);

			//スコア１０００加算
			score += 10000;

		}
	}

	//プレイヤーのHP管理
	if (playerHP == 0)
	{
		playerFlg = 0;  
	}
	//ボスと自機の当たり判定
	if (bossFlg == 1)
	{
		//距離判定
		float a = bossX - playerX;
		float b = bossY - playerY;
		float c = sqrt(a * a + b * b);
		if (c < 114)
		{

			playerFlg = 0;

			Explosion(playerX, playerY);
			
		}
	}
	//爆発
	for (int ex = 0; ex < expNum; ex++)
	{
		expMat[ex] = Math::Matrix::CreateTranslation(expX[ex], expY[ex], 0);
	}

	//ボス

	Math::Matrix trans = Math::Matrix::CreateTranslation(bossX, bossY, 0); //移動

	Math::Matrix scale= Math::Matrix::CreateScale(bossSize, bossSize, 0);  //拡縮

	Math::Matrix roteto= Math::Matrix::CreateRotationZ(DirectX::XMConvertToRadians(bossAngle)); //回転
	
	bossMat = scale * roteto * trans;  //拡縮＊回転＊移動



	/*bossMat = scale * trans;      */   //拡縮　*　移動　の順番！

	//ゲームクリアの処理
	for (int e = 0; e < enemyNum; e++)
	{
		if (score >= 10000)
		{
			enemyFlg[e] = 0;
			bossFlg = 0;

		}
	}
}

//↓最初の１フレーム目のみ実行される
void Scene::Init()
{
	//乱数の初期化（※必ずInitに一度だけ書く）
	srand(time(0));
	// 画像の読み込み処理
	charaTex.Load("Texture/player.png");
	backTex.Load("Texture/back.png");
	enemyTex.Load("Texture/enemy.png");
	bulletTex.Load("Texture/bullet.png");
	expTex.Load("Texture/explosion.png");
	clearTex.Load("Texture/clear.png");
	startTex.Load("Texture/start.png");
	overTex.Load("Texture/over.png");
	enterTex.Load("Texture/enter.png");

	//自機の初期化処理
	playerX = 0;
	playerY = -200;
	playerFlg = 1;
	playerAnimCnt = 0;
	playerHP = 30;
    

	for (int e = 0; e < enemyNum; e++)
	{
		enemyX[e] = rand()% (1280 + 1 - 64) - (640 - 32);//-640～640
		enemyY[e] = 360 + 32;
		enemyFlg[e] = 1;
	}

	//弾の初期化処理
	for (int bu = 0; bu < bulletNum; bu++)
	{
		bulletX[bu] = 0; 
		bulletY[bu] = 0;
		bulletFlg[bu] = 0;
	}

	shotWait = 0;

	//スコア
	score = 0;

	//爆発
	for (int ex = 0; ex < expNum; ex++)
	{
		expX[ex] = 0;
		expY[ex] = 0;
		expFlg[ex] = 0;
		expAnimCnt[ex] = 0;
	}
	//ボス
	bossX = 0;
	bossY = 360 + 32;
	bossFlg = 0;
	bossSize = 3;
	bossRadius = 96;
    bossHP = 100;
	bossAngle = 0;
}

//↓最後の1フレームで実行される
void Scene::Release()
{
	// 画像の解放処理
	charaTex.Release();
	backTex.Release();
	enemyTex.Release();
	bulletTex.Release();
	expTex.Release();
	clearTex.Release();
	startTex.Release();
	overTex.Release();
	enterTex.Release();
}

void Scene::ImGuiUpdate()
{
	return;

	ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiSetCond_Once);
	ImGui::SetNextWindowSize(ImVec2(200, 100), ImGuiSetCond_Once);

	// デバッグウィンドウ
	if (ImGui::Begin("Debug Window"))
	{
		ImGui::Text("FPS : %d", APP.m_fps);
	}
	ImGui::End();
}

void Scene::Reset()
{
	if (GetAsyncKeyState(VK_RETURN) & 0x8000)
	{
		//自機
		playerFlg = 1;
		playerX = 0;
		playerY = -200;

		//敵
		for (int e = 0; e < enemyNum; e++)
		{
			enemyFlg[e] = 1;
			enemyX[e] = rand() % (1280 + 1 - 64) - (640 - 32);
			enemyY[e] = rand() % 360 + 32;
		}
	}
}

void Scene::Explosion(float x, float y)
{
	for (int ex = 0; ex < expNum; ex++)
	{
		if (expFlg[ex] == 0)
		{
			expFlg[ex] = 1;
			expX[ex] = x;
			expY[ex] = y;
			expAnimCnt[ex] = 0;

			//1つだけ生成
			break;
		}
	}
}
