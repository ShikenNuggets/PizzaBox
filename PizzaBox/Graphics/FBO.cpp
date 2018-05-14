#include "FBO.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

FBO::FBO() {

}


FBO::~FBO() {

}

bool FBO::Initialize(const ScreenCoordinate& sc) {
	glEnable(GL_MULTISAMPLE);
	screenSize = sc;

	int msaa = 10;

	//FBO setup
	glGenFramebuffers(1, &fbo);

	//Color Buffer setup
	glGenTextures(1, &ColorBufferTexture);
	glBindTexture(GL_TEXTURE_2D, ColorBufferTexture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);

	//Depth Buffer setup
	glGenRenderbuffers(1, &DepthBuffer);
	glBindRenderbuffer(GL_RENDERBUFFER, DepthBuffer);
	glRenderbufferStorageMultisample(GL_RENDERBUFFER, msaa, GL_DEPTH_COMPONENT, screenSize.x, screenSize.y);

	// attach colorbuffer image to FBO
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, ColorBufferTexture, 0);
	// attach depthbuffer image to FBO
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, DepthBuffer);


	//Check that buffer has setup correctly
	CheckFBOStatus();
	

	return true;
} 

void FBO::Destroy() {
	glDeleteFramebuffers(1, &fbo);
	glDeleteTextures(1, &ColorBufferTexture);
	glDeleteRenderbuffers(1, &DepthBuffer);
}

void FBO::Render() {
	glBindTexture(GL_TEXTURE_2D, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, fbo);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindTexture(GL_TEXTURE_2D, ColorBufferTexture);
}


bool FBO::CheckFBOStatus() {
	GLenum status;
	status = glCheckFramebufferStatus(GL_DRAW_FRAMEBUFFER);

	switch (status) {
	case GL_FRAMEBUFFER_COMPLETE:
		break;
	case GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT:
		Debug::LogError("Framebuffer incomplete: Attachment is NOT complete. ", __FILE__, __LINE__);
		return false;
	case GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT:
		Debug::LogError("Framebuffer incomplete: No image is attached to FBO.", __FILE__, __LINE__);
		return false;
	case GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER:
		Debug::LogError("Framebuffer incomplete: Draw buffer.", __FILE__, __LINE__);
		return false;

	case GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER:
		Debug::LogError("Framebuffer incomplete: Read buffer.", __FILE__, __LINE__);
		return false;

	case GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE:
		Debug::LogError("Framebuffer incomplete: Multisample.", __FILE__, __LINE__);
		return false;
	case GL_FRAMEBUFFER_UNSUPPORTED:
		Debug::LogError("Framebuffer incomplete: Unsupported by FBO implementation.", __FILE__, __LINE__);
		return false;
	default:
		Debug::LogError("Framebuffer incomplete: Unknown error: " + glGetError(), __FILE__, __LINE__);
		return false;
	}

	return true;
}
unsigned int FBO::GetColorTexture() {
	return ColorBufferTexture;
}
