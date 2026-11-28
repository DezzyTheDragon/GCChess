#include <malloc.h>
#include <gccore.h>

//DEV NOTES:
//	Starting with the basics. Currently have just the VIDEO subsystem setup to get going with graphics
//	PAD subsystem is not initalized so no controller input
//BUILD NOTES:
//	When thrown into dolphin the emulator shows a blank green screen. Unsure if this is expected behavior but its not nothing.

static void *framebuffer[2] = {NULL, NULL};
GXRModeObj *rmode;

int main(int argc, char** argv){
	//Start the VIDEO system
	u32 fb = 0;
	VIDEO_Init();
	rmode = VIDEO_GetPreferredMode(NULL);
	framebuffer[0] = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
	framebuffer[1] = MEM_K0_TO_K1(SYS_AllocateFramebuffer(rmode));
	VIDEO_Configure(rmode);
	VIDEO_SetNextFramebuffer(framebuffer[fb]);
	VIDEO_SetBlack(FALSE);
	VIDEO_Flush();
	VIDEO_WaitVSync();
	if(rmode->viTVMode&VI_NON_INTERLACE) VIDEO_WaitVSync();
	
	while(SYS_MainLoop()) 
	{
		
		//VIDEO framebuffer stuff
		fb ^= 1;
		VIDEO_SetNextFramebuffer(framebuffer[fb]);
		VIDEO_Flush();
		VIDEO_WaitVSync();
	}
	return 0;
}