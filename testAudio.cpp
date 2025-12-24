// testAudio.cpp : 定义控制台应用程序的入口点。
//

#include "stdafx.h"
#include <windows.h>
#include "Aec\Aec\echo_control_mobile.h"
#include <conio.h>
#include <stdio.h>

int _tmain(int argc, _TCHAR* argv[])
{

	void* AecmInst;
	printf("create -- %d\n", WebRtcAecm_Create(&AecmInst));
	printf("init -- %d\n", WebRtcAecm_Init(AecmInst, 8000));
	AecmConfig config;
	config.cngMode = AecmTrue;
	config.echoMode = 4;

	printf("config -- %d\n", WebRtcAecm_set_config(AecmInst, config));

	FILE* fp = NULL;
	FILE* reffp = NULL;
	FILE* outfp = NULL;

	if (fopen_s(&fp, "d:\\record-2.pcm", "rb") != 0 || fp == NULL) {   //输入
		printf("empty file,please check the file name\n");
		return -1;
	}
	if (fopen_s(&outfp, "d:\\out_test.pcm", "wb") != 0 || outfp == NULL) {  //输出
		printf("failed to open output file\n");
		fclose(fp);
		return -1;
	}
	if (fopen_s(&reffp, "d:\\raw.pcm", "wb") != 0 || reffp == NULL) {  //输出
		printf("failed to open ref file\n");
		fclose(outfp);
		fclose(fp);
		return -1;
	}
	short readBuf[80];
	short refBuf[80];
	short outBuf[80];
	fread(refBuf, 2, 80, reffp);
	while (!feof(fp)) {
		fread(readBuf, 2, 80, fp);
		fread(refBuf, 2, 80, reffp);
		//参考音频
		printf("buffput------%d", WebRtcAecm_BufferFarend(AecmInst, refBuf, 80));

		//处理
		printf("process-----%d\n", WebRtcAecm_Process(AecmInst, refBuf, readBuf, outBuf, 80, 10));
		fwrite(outBuf, 2, 80, outfp);
		memcpy(refBuf, readBuf, 160);
	}
	printf("--------------end the process--------");
	_getch();
	fclose(fp);
	fclose(outfp);
	fclose(reffp);
	return 0;
}