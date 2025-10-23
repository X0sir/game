#include<iostream>
#include<graphics.h>
#include<cstdlib>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib") // 链接PlaySound的库

struct Ball
{
	double x, y, r;		//小球的原点坐标，半径
	bool flag;			//小球是否存活 ture-存活  false-消失
	COLORREF color;		//小球颜色
};

const int SCR_W = 1024; //屏幕窗口宽度
const int SCR_H = 500;  //屏幕窗口高度
const int MAP_W = SCR_W * 2; //背景图片宽度
const int MAP_H = SCR_H * 2; //背景图片高度
const int FD_NUM = 200;   //食物小球个数
const int AI_NUM = 40;		//AI小球个数
const double SPF = 1000 / 70;	//每帧图像绘制所需的时间（毫秒）

IMAGE MAP(MAP_W, MAP_H);     //创建地图

void SCR_Draw();         //屏幕窗口绘制
void MAP_Draw();         //地图绘制
void FD_Draw();			//食物小球绘制
void PL_Draw();			//玩家小球绘制
void AI_Draw();			//AI小球绘制
void GAME_Draw();		//游戏绘制
void FD_Init();			//食物小球初始化
void PL_Init();			//玩家小球初始化、
void AI_Init();			//AI小球初始化
void GAME_Init();       //游戏初始化
void GAME_Music();		//背景音乐
void PL_Control(int step);	//玩家小球的控制
void Camera_Poa();		//视角框跟随玩家小球
double CC_Aistance(Ball b1, Ball b2);	//玩家小球与食物小球之间的距离
void PL_Eat_FD();		//玩家小球吃食物小球
void PL_Eat_AI();		//玩家小球吃AI小球
void AI_Eat_FD();		//AI小球吃食物小球
void AI_Eat_AI(Ball* AI_Catch, Ball* AI_Run);	//AI小球吃AI小球
void AI_Eat_PL();		//AI小球吃玩家小球
void FD_Add(int i);		//补充食物小球
void AI_AutoMove();		//AI小球的自动移动(大球追小球原则)
void AI_Catch(Ball* AI_Catch, Ball* AI_Run, int step);		//AI小球的追逐


Ball FD_Ball[FD_NUM];   //创建FD_NUM个小球
Ball PL_Ball;   //创建玩家小球
Ball AI_Ball[AI_NUM];
POINT REF_xy;   //创建视角框参考点

int main() {
	initgraph(SCR_W, SCR_H, SHOWCONSOLE); //设置窗口
	GAME_Init();			//游戏初始化
	while (true) {
		clock_t Start_Draw_Time = clock();		//记录绘制开始时钟节拍
		GAME_Draw();			//游戏绘制
		clock_t Frame_Draw_Time = clock() - Start_Draw_Time;	//记录绘制结束时钟节拍
		if (Frame_Draw_Time < SPF) {
			clock_t DelayTime = SPF - Frame_Draw_Time;
			Sleep(DelayTime);			//控制停顿
		}
		PL_Control(6);	//玩家小球的控制
		PL_Eat_FD();	//玩家小球吃食物小球
		PL_Eat_AI();	//玩家小球吃AI小球
		AI_AutoMove();		//AI小球的自动移动
	}
	std::cin.get();
	return 0;
}

//屏幕窗口绘制
void SCR_Draw() {
	SetWorkingImage(); //设置当前屏幕窗口为绘制设备
	Camera_Poa();
	putimage(0, 0, SCR_W, SCR_H, &MAP, REF_xy.x, REF_xy.y); //加载图片
}

//食物小球绘制
void FD_Draw() {
	for (int i = 0;i < FD_NUM;i++) {
		if (FD_Ball[i].flag) {
			setfillcolor(FD_Ball[i].color);			//填充小球颜色
			solidcircle(FD_Ball[i].x, FD_Ball[i].y, FD_Ball[i].r);	//绘制实心小球
		}
	}
}

//玩家小球绘制
void PL_Draw() {
	if (PL_Ball.flag) {
		setfillcolor(PL_Ball.color);			//填充小球颜色
		solidcircle(PL_Ball.x, PL_Ball.y, PL_Ball.r);	//绘制实心小球

		setbkmode(TRANSPARENT);
		settextcolor(BLACK);
		settextstyle(17, 0, _T("Consolas"));
		outtextxy(PL_Ball.x - 20, PL_Ball.y - 10, _T("小火山🌋"));	//设置玩家小球的名称
	}
}

//AI小球绘制
void AI_Draw() {
	for (int i = 0;i < AI_NUM;i++) {
		if (AI_Ball[i].flag) {
			setfillcolor(AI_Ball[i].color);			//填充小球颜色
			solidcircle(AI_Ball[i].x, AI_Ball[i].y, AI_Ball[i].r);	//绘制实心小球
		}
	}
}

//地图绘制
void MAP_Draw() {
	SetWorkingImage(&MAP); //设置地图为当前绘图设备
	setbkcolor(WHITE);     //设置当前地图背景颜色
	cleardevice();         //使用当前设置背景颜色清空图片
}

//游戏绘制
void GAME_Draw() {
	MAP_Draw();
	FD_Draw();
	PL_Draw();
	AI_Draw();
	SCR_Draw();
}

//食物小球初始化
void FD_Init() {
	for (int i = 0;i < FD_NUM;i++) {
		FD_Ball[i].x = std::rand() % MAP_W;		//随机生成小球的圆心x
		FD_Ball[i].y = std::rand() % MAP_H;		//随机生成小球的圆心y
		FD_Ball[i].r = std::rand() % 10 + 1;	//随机生成小球的半径r
		FD_Ball[i].flag = true;
		FD_Ball[i].color = RGB(std::rand() % 256, std::rand() % 256, std::rand() % 256);	//随机生成小球的颜色
	}
}

//玩家小球初始化
void PL_Init() {
	PL_Ball.x = std::rand() % MAP_W;		//随机生成小球的圆心x
	PL_Ball.y = std::rand() % MAP_H;		//随机生成小球的圆心y
	PL_Ball.r = 13;	//随机生成小球的半径r
	PL_Ball.color = RED;	//随机生成小球的颜色
	PL_Ball.flag = true;
}

//AI小球初始化
void AI_Init() {
	for (int i = 0;i < AI_NUM;i++) {
		AI_Ball[i].x = std::rand() % MAP_W;		//随机生成小球的圆心x
		AI_Ball[i].y = std::rand() % MAP_H;		//随机生成小球的圆心y
		AI_Ball[i].r = std::rand() % 10 + 20;	//随机生成小球的半径r
		AI_Ball[i].flag = true;
		AI_Ball[i].color = RGB(std::rand() % 256, std::rand() % 256, std::rand() % 256);	//随机生成小球的颜色
	}
}

//游戏初始化
void GAME_Init() {
	std::srand(time(0));
	FD_Init();
	PL_Init();
	AI_Init();
	GAME_Music();
}

//背景音乐		"C:\Users\徐\OneDrive\Desktop\XIAOX8 - 滑雪大冒险 (赛马娘版).wav"
void GAME_Music() {
	mciSendString("open music/XIAOX8 - 滑雪大冒险 (赛马娘版).mp3 alias myAudio", NULL, 0, NULL);
	mciSendString("play myAudio", NULL, 0, NULL);
}

//玩家小球的控制
void PL_Control(int step) {
	//获取异步按键的状态（玩家小球上移一步）
	if (GetAsyncKeyState(VK_UP)) {
		if ((PL_Ball.y - PL_Ball.r) > 0) {
			PL_Ball.y -= step;
		}
	}
	//获取异步按键的状态（玩家小球下移一步）
	if (GetAsyncKeyState(VK_DOWN)) {
		if ((PL_Ball.y + PL_Ball.r) < MAP_H) {
			PL_Ball.y += step;
		}
	}
	//获取异步按键的状态（玩家小球上移左步）
	if (GetAsyncKeyState(VK_LEFT)) {
		if ((PL_Ball.x - PL_Ball.r) > 0) {
			PL_Ball.x -= step;
		}
	}
	//获取异步按键的状态（玩家小球上移右步）
	if (GetAsyncKeyState(VK_RIGHT)) {
		if ((PL_Ball.x + PL_Ball.r) < MAP_W) {
			PL_Ball.x += step;
		}
	}
}

//获取视角框的坐标点
void Camera_Poa() {
	REF_xy.x = PL_Ball.x - SCR_W / 2;
	REF_xy.y = PL_Ball.y - SCR_H / 2;

	//防止视角框越界
	if (REF_xy.x < 0) REF_xy.x = 0;
	if (REF_xy.y < 0) REF_xy.y = 0;
	if (REF_xy.x > (MAP_W - SCR_W)) REF_xy.x = MAP_W - SCR_W;
	if (REF_xy.y > (MAP_H - SCR_H)) REF_xy.y = MAP_H - SCR_H;
}

//玩家小球与食物小球之间的距离
double CC_Aistance(Ball b1, Ball b2) {
	return sqrt((b1.x - b2.x) * (b1.x - b2.x) + (b1.y - b2.y) * (b1.y - b2.y));
}

//玩家小球吃食物小球
void PL_Eat_FD() {
	//玩家小球吃食物小球的标准：遍历与所有食物小球的距离，如果小于等于其半径就会被吃
	int i;
	for (i = 0;i < FD_NUM;i++) {
		if (CC_Aistance(PL_Ball, FD_Ball[i]) <= PL_Ball.r && PL_Ball.r > FD_Ball[i].r && FD_Ball[i].flag) {
			FD_Ball[i].flag = false;
			PL_Ball.r += FD_Ball[i].r / 10;
		}
		//食物小球消失后进行补充
		if (!FD_Ball[i].flag) {
			FD_Add(i);
		}
	}
}

//玩家小球吃AI小球
void PL_Eat_AI() {
	for (int i = 0;i < AI_NUM;i++) {
		if (CC_Aistance(PL_Ball, AI_Ball[i]) <= PL_Ball.r && PL_Ball.r > AI_Ball[i].r && AI_Ball[i].flag) {
			AI_Ball[i].flag = false;
			PL_Ball.r += AI_Ball[i].r / 10;
		}
	}
}

//补充食物小球
void FD_Add(int i) {
	FD_Ball[i].x = std::rand() % MAP_W;		//随机生成小球的圆心x
	FD_Ball[i].y = std::rand() % MAP_H;		//随机生成小球的圆心y
	FD_Ball[i].r = std::rand() % 10 + 1;	//随机生成小球的半径r
	FD_Ball[i].flag = true;
	FD_Ball[i].color = RGB(std::rand() % 256, std::rand() % 256, std::rand() % 256);	//随机生成小球的颜色
}

//AI小球的自动移动(大球追小球原则)
void AI_AutoMove() {
	for (int i = 10;i < AI_NUM;i++) {
		int scale = MAP_W;
		int index = -1;
		if (AI_Ball[i].flag) {
			for (int j = i + 1;j < AI_NUM;j++) {
				if (AI_Ball[i].r > AI_Ball[j].r && AI_Ball[j].flag) {
					if (CC_Aistance(AI_Ball[i], AI_Ball[j]) < scale) {
						scale = CC_Aistance(AI_Ball[i], AI_Ball[j]);
						index = j;
					}
				}
			}
		}
		if (index != -1) {
			AI_Catch(&AI_Ball[i], &AI_Ball[index], 1);
		}
	}
}

//AI小球的追逐
void AI_Catch(Ball* AI_Catch, Ball* AI_Run, int step) {
	if (AI_Catch->x < AI_Run->x){
		AI_Catch->x += step;
		AI_Eat_FD();
		AI_Eat_AI(AI_Catch, AI_Run);
		AI_Eat_PL();
	}
	else {
		AI_Catch->x -= step;
		AI_Eat_FD();
		AI_Eat_AI(AI_Catch, AI_Run);
		AI_Eat_PL();
	}	
	if (AI_Catch->y < AI_Run->y) {
		AI_Catch->y += step;
		AI_Eat_FD();
		AI_Eat_AI(AI_Catch, AI_Run);
		AI_Eat_PL();
	}	
	else {
		AI_Catch->y -= step;
		AI_Eat_FD();
		AI_Eat_AI(AI_Catch, AI_Run);
		AI_Eat_PL();
	}
}

//AI小球吃食物小球
void AI_Eat_FD() {
	for (int i = 0;i < AI_NUM;i++) {
		for (int j = 0;j < FD_NUM;j++) {
			if (CC_Aistance(AI_Ball[i], FD_Ball[j]) < AI_Ball[i].r && AI_Ball[i].r > FD_Ball[j].r && FD_Ball[j].flag) {
				FD_Ball[j].flag = false;
				AI_Ball[i].r += FD_Ball[j].r / 10;
			}
			//食物小球消失后进行补充
			if (!FD_Ball[i].flag) {
				FD_Add(i);
			}
		}
	}
}

//AI小球吃AI小球
void AI_Eat_AI(Ball* AI_Catch, Ball* AI_Run) {
	if (CC_Aistance(*AI_Catch, *AI_Run) <= AI_Catch->r && AI_Catch->r > AI_Run->r && AI_Run->flag) {
		AI_Run->flag = false;
		AI_Catch->r += AI_Run->r /10;
	}
}

//AI小球吃玩家小球
void AI_Eat_PL() {
	for (int i = 0;i < AI_NUM;i++) {
		if (CC_Aistance(AI_Ball[i],PL_Ball) <= AI_Ball[i].r && PL_Ball.r < AI_Ball[i].r && PL_Ball.flag) {
			PL_Ball.flag = false;
			AI_Ball[i].r += PL_Ball.r / 10;
		}
	}
}