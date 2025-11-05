#include<iostream>
#include<random>
#include<easyx.h>
#include<mmsystem.h>
#pragma comment(lib,"winmm.lib")
using namespace std;


#define row 10 //行
#define col 10 //列
#define minenum 20 //雷数
#define imgSize 40 //贴图大小
int map[row][col] = { 0 };


//============音频播放==============
void PlayVoice()
{
	mciSendString("open ./扫雷资源/voices/打开格子.mp3 alias bgm1", NULL, 0, NULL);
	mciSendString("open ./扫雷资源/voices/标记地雷.mp3 alias bgm2", NULL, 0, NULL);
	mciSendString("open ./扫雷资源/voices/取消标记.mp3 alias bgm3", NULL, 0, NULL);
	mciSendString("open ./扫雷资源/voices/爆炸.mp3 alias bgm4", NULL, 0, NULL);
	mciSendString("open ./扫雷资源/voices/游戏胜利.mp3 alias bgm5", NULL, 0, NULL);
}

//============音频播放==============
void CloseVoice()
{
	mciSendString("close bgm1", NULL, 0, NULL);
	mciSendString("close bgm2", NULL, 0, NULL);
	mciSendString("close bgm3", NULL, 0, NULL);
	mciSendString("close bgm4", NULL, 0, NULL);
	mciSendString("close bgm5", NULL, 0, NULL);
}
//=============加载资源================
IMAGE imgs[14];
void LoadResource()
{
	
	for (int i = 0; i < 14; i++)
	{
		char imgPath[50] = { 0 };
		sprintf_s(imgPath, "./扫雷资源/images/%d.png", i);
		loadimage(&imgs[i], imgPath,imgSize,imgSize);
		//putimage(i * 45, 0, imgs + i);
	
	}
}

//=============初始化地图==============
void InitMap()
{
	LoadResource();

	//清除数据
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			map[i][j] = 0;
		}
		
	}
	//随机地雷
	srand((unsigned int)time(NULL));
	for (int i = 0; i < minenum; i++)
	{
		int r = rand() % row;
		int c = rand() % col;
		if (map[r][c] == 0)
		{
			map[r][c] = -1;//-1表示地雷
		}		
	}


	//给地雷周围标明数字
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			int counts = 0;
			if (map[i][j] == 0)
			{
				//遍历8个方向
				for (int dx = -1; dx<=1; dx++)
				{
					for (int dy = -1; dy <= 1; dy++)
					{
						int tx = i + dx;
						int ty = j + dy;
						if (tx >= 0 && tx < row && ty >= 0 && ty < col && map[tx][ty] == -1)counts++;
					}
				}			
				map[i][j] = counts;
			}
			else map[i][j] = -1;		
		}
	}

	//加密格子
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			map[i][j] += 20;
		}
	}

}
//=============展示数据================
void ShowData()
{
	//查看
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			printf("%2d  ", map[i][j]);
		}
		cout << endl;
	}
}

//=============贴图====================
void DrawMap()
{
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			//贴数字
			if (map[i][j] >= 0 && map[i][j] <= 8)
			{
				putimage(j * imgSize, i * imgSize, &imgs[map[i][j]]);
			}
			//贴雷
			else if (map[i][j] == -1)
			{
				putimage(j * imgSize, i * imgSize, &imgs[13]);
			}
			//贴加密格子
			else if (map[i][j] >= 19 && map[i][j] <= 28)
			{
				putimage(j * imgSize, i * imgSize, &imgs[9]);
			}
			//贴旗子
			else if (map[i][j] >= 39)
			{
				putimage(j * imgSize, i * imgSize, &imgs[10]);
			}
		}
	}


}
//===========空白格子炸开===========
void BoomBlank(int r, int c)
{
	if (map[r][c] == 0)//点击格子，如果是空白格子
	{
		//遍历8个方向
		for (int dx = -1; dx <= 1; dx++)
		{
			for (int dy = -1; dy <= 1; dy++)
			{
				int tx = r + dx;
				int ty = c + dy;
				if (tx >= 0 && tx < row && ty >= 0 && ty < col
					&& map[tx][ty] >= 19&&map[r][c]<=28)//如果四周是加密格子，就打开
				{
					map[tx][ty] -= 20;
					BoomBlank(tx, ty);
				}
			}
		}
	}
}

//============鼠标操作=================
void MouseMsg(ExMessage* msg)
{
	//根据鼠标点击的坐标求出对应的数组下标
	int r = msg->y / imgSize;
	int c = msg->x / imgSize; 
	//printf("%d %d\n", r, c);
	
	//左键打开格子
	if (msg->message == WM_LBUTTONDOWN)
	{
		//播放音乐
		
		//如果是加密格子，才可以打开
		if (map[r][c] >= 19 && map[r][c] <= 28)
		{		
			mciSendString("seek bgm1 to start", NULL, 0, NULL);
			mciSendString("play bgm1", NULL, 0, NULL);
			map[r][c] -= 20;
			BoomBlank(r, c);
		}		
	}
	//右键标记地雷、取消标记
	else if (msg->message == WM_RBUTTONDOWN)
	{

		//如果是加密格子，才可以标记
		if (map[r][c] >= 19 && map[r][c] <= 28)
		{
			mciSendString("seek bgm2 to start", NULL, 0, NULL);
			mciSendString("play bgm2", NULL, 0, NULL);
			map[r][c] += 20;
		}
		//如果是旗子，才可以取消标记
		else if (map[r][c] >= 39)
		{
			/*mciSendString("seek bgm3 to start", NULL, 0, NULL);
			mciSendString("play bgm3", NULL, 0, NULL);*/
			map[r][c] -= 20;
		}
	}
}

//============游戏结束================
void isWin(int r,int c)
{
	//点到了雷的加密格子，输了
	if (map[r][c]==-1)
	{
		mciSendString("seek bgm4 to start", NULL, 0, NULL);
		mciSendString("play bgm4", NULL, 0, NULL);
		DrawMap();
		int select = MessageBox(GetHWnd(), "怎么这么菜啊哈哈哈", "提示", MB_OKCANCEL);
		if (select == IDOK)//再来一把
		{
			InitMap();
		}
		else
		{
			exit(0);//退出
		}
	}
		
	//点开了不是雷的全部格子，赢了
	int counts = 0;
	for (int i = 0; i < row; i++)
	{
		for (int j = 0; j < col; j++)
		{
			if (map[i][j] >= 0 && map[i][j] <= 8)counts++;
		}
	}
	if (counts == row * col - minenum)
	{
		DrawMap();
		mciSendString("seek bgm5 to start", NULL, 0, NULL);
		mciSendString("play bgm5", NULL, 0, NULL);
		int select = MessageBox(GetHWnd(), "赢了哈哈哈", "恭喜你", MB_OKCANCEL);
		if (select == IDOK)//再来一把
		{
			InitMap();
		}
		else
		{
			exit(0);//退出
		}
	}


	
}


//==========主函数================
int main()
{
	//创建窗口
	initgraph(imgSize * row, imgSize * col);
	//地图数据
	InitMap();
	//播放音频
	PlayVoice();
	

	//游戏主循环
	while (true)
	{
		//处理消息
		ExMessage msg;
		while (peekmessage(&msg))
		{
			
			switch (msg.message)
			{
			case WM_LBUTTONDOWN:
			case WM_RBUTTONDOWN:
				MouseMsg(&msg);
				system("cls");
				ShowData(); 			
				isWin(msg.y/imgSize,msg.x/imgSize);	
				
				
				break;
			}
		}

		DrawMap();
		
	}

	
	CloseVoice();//关闭音频
	getchar();//防止闪退
	return 0;
}