#include "ShadowFBO.h"


using namespace PizzaBox;

const unsigned int SHADOW_WIDTH = 1024, SHADOW_HEIGHT = 1024; //TODO ALLOW USER TO SET SHADOW WIDTH AND HEIGHT TO 512 1024 2048 ETC ETC 

ShadowFBO::ShadowFBO(const ScreenCoordinate& screenSize_) : BaseFBO(screenSize_){

}

bool ShadowFBO::Initialize() {
	glGenFramebuffers(1, &frameBuffer);
	Bind();
	unsigned int depthMap;
	glGenTextures(1, &depthMap);
	glBindTexture(GL_TEXTURE_2D, depthMap);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT,
		SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMap, 0);
	glDrawBuffer(GL_NONE);
	glReadBuffer(GL_NONE);
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	Unbind();
	return CheckFBOStatus();
}


ShadowFBO::~ShadowFBO()
{
}

void ShadowFBO::Destroy() {
	glDeleteFramebuffers(1, &frameBuffer);
	glDeleteRenderbuffers(1, &depthMap);
	glDeleteRenderbuffers(1, &depthBuffer);
}