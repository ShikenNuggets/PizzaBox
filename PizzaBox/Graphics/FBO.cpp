#include "FBO.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

FBO::FBO() {

}


FBO::~FBO() {

}

bool FBO::Initialize(const ScreenCoordinate& sc) {
	screenSize = sc;

	//FBO setup
	glGenFramebuffers(1, &fbo);
	glGenTextures(1, &ColorBufferTexture);
	glGenRenderbuffers(1, &DepthBuffer);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);

	//Color Buffer setup
	glBindTexture(GL_TEXTURE_2D, ColorBufferTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ColorBufferTexture, 0);

	//Depth Buffer setup
	glBindRenderbuffer(GL_RENDERBUFFER, DepthBuffer);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y);
	glFramebufferRenderbuffer(GL_DRAW_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, DepthBuffer);

	//Check that buffer has setup correctly
	CheckFBOStatus();
	

	return true;
} 

void FBO::Destroy() {
	glDeleteFramebuffers(1, &fbo);
	glDeleteRenderbuffers(1, &DepthBuffer);
	glDeleteTextures(1, &ColorBufferTexture);
}

void FBO::Render() {
	glBindTexture(GL_TEXTURE_2D, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, ColorBufferTexture);
}

int FBO::GetColorTexture() {
	return ColorBufferTexture;
}

void FBO::SetTexture(int texute) {
	ColorBufferTexture = texute;
	glBindTexture(GL_TEXTURE_2D, ColorBufferTexture);
}

bool FBO::CheckFBOStatus() {
	GLenum status;
	status = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);

	switch (status) {
	case GL_FRAMEBUFFER_COMPLETE:
		break;

	case GL_FRAMEBUFFER_UNSUPPORTED:
		/* choose different formats */
		break;

	default:
		Debug::LogError("FrameBuffer failure: " + glGetError(), __FILE__, __LINE__);
		return false;
	}

	return true;
}