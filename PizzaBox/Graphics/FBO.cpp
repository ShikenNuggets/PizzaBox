#include "FBO.h"
#include "../Tools/Debug.h"

using namespace PizzaBox;

FBO::FBO(const ScreenCoordinate& sc) : screenSize(sc), frameBuffer(0), ColorBuffer(0), DepthBuffer(0), ColorTexture(0), DepthTexture(0) {

}
 
FBO::~FBO() {
	
}
 
void FBO::Destroy() {
	glDeleteFramebuffers(1, &frameBuffer);
	glDeleteTextures(1, &ColorTexture);
	glDeleteTextures(1, &DepthTexture);
	glDeleteRenderbuffers(1, &DepthBuffer);
	glDeleteRenderbuffers(1, &ColorBuffer);
}

void FBO::Render() {
	glBindTexture(GL_TEXTURE_2D, 0);
	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer); 
	glBindTexture(GL_TEXTURE_2D, ColorTexture); 
}

void FBO::BindMultiSampledBuffer() {
	glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
}

unsigned int FBO::CreateFrameBuffer()  {
	unsigned int frameBufferz;
	glGenFramebuffers(1, &frameBufferz);						//generate name for frame buffer 
	glBindFramebuffer(GL_FRAMEBUFFER, frameBufferz);			//create the framebuffer
	//glDrawBuffer(GL_COLOR_ATTACHMENT0);
	return frameBufferz;
}

//Creates a texture and sets it as the colour buffer attachment
unsigned int FBO::CreateColorTextureAttachment() {
	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, screenSize.x, screenSize.y, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	//glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 , GL_TEXTURE_2D, texture, 0);
	return texture;
}

unsigned int FBO::CreateDepthTextureAttachment() {
	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y, 0, GL_DEPTH_COMPONENT, GL_FLOAT, 0);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, texture, 0);
	return texture;
}

unsigned int FBO::CreateMultisampledColorTextureAttachment() {
	unsigned int textureMultiSampled;
	glGenTextures(1, &textureMultiSampled);
	glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, textureMultiSampled);
	glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, 4, GL_RGB, screenSize.x, screenSize.y, GL_TRUE);
	glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, 0);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, textureMultiSampled, 0);
	return textureMultiSampled;
}

//Create a Depth buffer and attaches it to the frame buffer
unsigned int FBO::CreateDepthBufferAttachment() {
	unsigned int depthBuffer;
	glGenRenderbuffers(1, &depthBuffer);
	glBindRenderbuffer(GL_RENDERBUFFER, depthBuffer);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, screenSize.x, screenSize.y);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, depthBuffer);
	return depthBuffer;
}

unsigned int FBO::CreateMultisampledDepthBufferAttachment() {
	unsigned int DepthBufferMultiSampled;
	glGenRenderbuffers(1, &DepthBufferMultiSampled);
	glBindRenderbuffer(GL_RENDERBUFFER, DepthBufferMultiSampled);
	glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_DEPTH24_STENCIL8, screenSize.x, screenSize.y);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, DepthBufferMultiSampled);
	return DepthBufferMultiSampled;
}

unsigned int FBO::CreateMultisampledColorBufferAttachment() {
	unsigned int ColorBufferMultiSampled;
	glGenRenderbuffers(1, &ColorBufferMultiSampled);
	glBindRenderbuffer(GL_RENDERBUFFER, ColorBufferMultiSampled);
	glRenderbufferStorageMultisample(GL_RENDERBUFFER, 4, GL_RGBA8, screenSize.x, screenSize.y);
	glBindRenderbuffer(GL_RENDERBUFFER, 0);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, ColorBufferMultiSampled);
	return ColorBufferMultiSampled;
}

void FBO::ResolveToFBO(FBO* mul) {
	//Here mul should be the framebuffer that the texture is attach to that is not multisampled
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, mul->frameBuffer);
	//glBindFramebuffer(GL_READ_FRAMEBUFFER, frameBuffer); 
	glBlitFramebuffer(0, 0, screenSize.x, screenSize.y, 0, 0, screenSize.x, screenSize.y, GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT, GL_NEAREST);
	UnBindFrameBuffer();
}
 
void FBO::ResolveToScreen() {	
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);					//this would be the same as unbinding the buffer
	glBindFramebuffer(GL_READ_FRAMEBUFFER, frameBuffer); 
	glBlitFramebuffer(0, 0, screenSize.x, screenSize.y, 0, 0, screenSize.x, screenSize.y, GL_COLOR_BUFFER_BIT, GL_NEAREST); 
}

void FBO::UnBindFrameBuffer() {
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void FBO::UpdateScreenSize(const ScreenCoordinate& sc) {
	screenSize = sc;
}

unsigned int FBO::GetColorTexture() {
	return ColorTexture;
}

unsigned int FBO::GetDepthTexture() {
	return DepthTexture;
}

bool FBO::CheckFBOStatus() {
	GLenum status;
	status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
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
		case GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS:
			Debug::LogError("Framebuffer incomplete: GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS", __FILE__, __LINE__);
			return false;
		case GL_FRAMEBUFFER_UNDEFINED:
			Debug::LogError("Framebuffer incomplete: GL_FRAMEBUFFER_UNDEFINED", __FILE__, __LINE__);
			return false;
		case GL_INVALID_ENUM:
			Debug::LogError("Framebuffer incomplete: GL_INVALID_ENUM ", __FILE__, __LINE__);
			return false;
		default:
			Debug::LogError("Framebuffer incomplete: Unknown error: ", __FILE__, __LINE__);
			return false;
	} 
	return true;
}

