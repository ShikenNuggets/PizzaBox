#ifndef OPENGL_API_H
#define OPENGL_API_H

//Check if glew is available 
#if __has_include("glew.h")
	#include <glew.h>	
#endif

#include "APIParent.h"
#include <iostream>

namespace PizzaBox{
	enum GLCalls{
		//OpenGL Types
		Type_vertex_shader			= GL_VERTEX_SHADER,
		Type_fragment_shader		= GL_FRAGMENT_SHADER,
		Type_float					= GL_FLOAT,
		Type_int					= GL_INT,
		Type_unsigned_int			= GL_UNSIGNED_INT,
		Type_unsigned_byte			= GL_UNSIGNED_BYTE,
		Type_array_buffer			= GL_ARRAY_BUFFER,
		Type_element_array_buffer	= GL_ELEMENT_ARRAY_BUFFER,

		//OpenGL Caps
		Cap_depth_test			= GL_DEPTH_TEST,
		Cap_depth_clamps		= GL_DEPTH_CLAMP,
		Cap_multisample			= GL_MULTISAMPLE,
		Cap_cull_face			= GL_CULL_FACE,
		Cap_blend				= GL_BLEND,
		Cap_debug_output		= GL_DEBUG_OUTPUT,

		//OpenGL targets
		Target_texture_2D				= GL_TEXTURE_2D,
		Target_texture_3D				= GL_TEXTURE_3D,
		Target_cube_map_texture			= GL_TEXTURE_CUBE_MAP,
		Target_frame_buffer				= GL_FRAMEBUFFER,
		Target_draw_frame_buffer		= GL_DRAW_FRAMEBUFFER,
		Target_read_frame_buffer		= GL_READ_FRAMEBUFFER,
		Target_multisample_texture_2D	= GL_TEXTURE_2D_MULTISAMPLE,

		//OpenGL Modes
		Mode_back				= GL_BACK,
		Mode_counter_Clockwise	= GL_CCW,
		Mode_triangle			= GL_TRIANGLES,
		Mode_lines				= GL_LINES,
		Mode_none				= GL_NONE,

		//OpenGL usage
		Usage_static_draw		= GL_STATIC_DRAW,
		Usage_stream_draw		= GL_STREAM_DRAW,

		//OpenGL filters
		Filter_nearest			= GL_NEAREST,
		Filter_linear			= GL_LINEAR,
		Filter_clamp_to_edge	= GL_CLAMP_TO_EDGE,
		Filter_repeat			= GL_REPEAT,
		Filter_mipmap_linear	= GL_LINEAR_MIPMAP_LINEAR,

		//OpenGL pname LIKE IM SUPPOSE TO KNOW WHAT THAT IS
		Pname_texture_mag_filter	= GL_TEXTURE_MAG_FILTER,
		Pname_texture_min_filter	= GL_TEXTURE_MIN_FILTER,
		Pname_texture_wrap_s		= GL_TEXTURE_WRAP_S,
		Pname_texture_wrap_t		= GL_TEXTURE_WRAP_T,
		Pname_border_color			= GL_TEXTURE_BORDER_COLOR,
		Pname_texture_lod_bias		= GL_TEXTURE_LOD_BIAS,

		//OpenGL internal format
		Format_depth_component		= GL_DEPTH_COMPONENT,
		Format_rgba8				= GL_RGBA8,
		Format_depth24_stencil8		= GL_DEPTH24_STENCIL8,
		Format_rgb					= GL_RGB,

		//OpenGL Data types
		link_status					= GL_LINK_STATUS,
		active_uniforms				= GL_ACTIVE_UNIFORMS,
		active_uniforms_max_length	= GL_ACTIVE_UNIFORM_MAX_LENGTH,
		max_texture_image_units		= GL_MAX_TEXTURE_IMAGE_UNITS,
		info_log_length				= GL_INFO_LOG_LENGTH,

		//sFactor & dFactor
		src_alpha			= GL_SRC_ALPHA,
		minus_src_alpha		= GL_ONE_MINUS_SRC_ALPHA,

		//BitField
		BitField_color_bit			= GL_COLOR_BUFFER_BIT,
		BitField_depth_bit			= GL_DEPTH_BUFFER_BIT,

		//MISC
		dont_care			= GL_DONT_CARE,

		//OpenGL Framebuffer status types
		Status_complete = GL_FRAMEBUFFER_COMPLETE,
		Status_incomeplete_attachment = GL_FRAMEBUFFER_INCOMPLETE_ATTACHMENT,
		Status_missing_attachment = GL_FRAMEBUFFER_INCOMPLETE_MISSING_ATTACHMENT,
		Status_incomeplete_draw_buffer = GL_FRAMEBUFFER_INCOMPLETE_DRAW_BUFFER,
		Status_incomeplete_read_buffer = GL_FRAMEBUFFER_INCOMPLETE_READ_BUFFER,
		Status_incomeplete_multisample = GL_FRAMEBUFFER_INCOMPLETE_MULTISAMPLE,
		Status_unsupported = GL_FRAMEBUFFER_UNSUPPORTED,
		Status_incomeplete_layer_targets = GL_FRAMEBUFFER_INCOMPLETE_LAYER_TARGETS,
		Status_undefined = GL_FRAMEBUFFER_UNDEFINED,
		Status_invalid_enum = GL_INVALID_ENUM,
	};

	class OpenGLAPI : public APIParent{
	public:
		bool Initalize() override;

		static void CullFace(unsigned int face_){ glCullFace(face_); }
		static void FrontFace(unsigned int face_){ glFrontFace(face_); }
		static void Enable(unsigned int caps_){ glEnable(caps_); }
		static void Disable(unsigned int caps_){ glDisable(caps_); }
		static void ClearBit(unsigned int bits_){ glClear(bits_); }
		static void SetClearColor(float r_, float g_, float b_, float a_) { glClearColor(r_, g_, b_, a_); }
		
		//Opengl shader code
		static void ShaderSource(unsigned int shader_, unsigned int count_, const char* text_, const int* length_){ glShaderSource(shader_, count_, &text_, length_); }
		static void CompileShader(unsigned int shader_){ glCompileShader(shader_); }

		static void GetShaderiv(unsigned int shader_, unsigned int pname_,int &data_){ glGetShaderiv(shader_, pname_, &data_); }
		static void GetProgramiv(unsigned int shader_, unsigned int pname_, int &data_){ glGetProgramiv(shader_, pname_, &data_); }
		
		//Use reference of variable to return a value
		static void GetActiveUniform(unsigned int shader_, unsigned int &index_, int maxLength_, int &length_, int &size_, unsigned int &type_, char* name_){ glGetActiveUniform(shader_, index_, maxLength_, &length_, &size_, &type_, name_); }
		static void GetProgramInfoLog(unsigned int program_, int &size_, std::string &log){ glGetProgramInfoLog(program_, size_, &size_, &log[0]); }

		static void AttachShader(unsigned int program_, unsigned int shader_){ glAttachShader(program_, shader_); }
		static void LinkShader(unsigned int shader_){ glLinkProgram(shader_); }
		static void DeleteProgram(unsigned int program_){ glDeleteProgram(program_); }
		static void DeleteShader(unsigned int shader_){ glDeleteShader(shader_); }
		static void DetachShader(unsigned int program_, unsigned int shader_){ glDetachShader(program_, shader_); }
		static void UseProgarm(unsigned int program_){ glUseProgram(program_); }

		//Opengl uniform bind functions
		static void BindUniform1Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform1fv(uniformID_, count, &value_); }
		static void BindUniform2Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform2fv(uniformID_, count, &value_); }
		static void BindUniform3Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform3fv(uniformID_, count, &value_); }
		static void BindUniform4Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform4fv(uniformID_, count, &value_); }

		static void BindUniformMatrix3(unsigned int uniformID_, unsigned int count, bool tranpose_, float &value_){ glUniformMatrix3fv(uniformID_, count, tranpose_, &value_); }
		static void BindUniformMatrix4(unsigned int uniformID_, unsigned int count, bool tranpose_, float &value_){ glUniformMatrix4fv(uniformID_, count, tranpose_, &value_); }

		static void ActiveTexture(int value_){ glActiveTexture(value_); }
		static void BindTexture(unsigned int target_,unsigned int value_){ glBindTexture(target_, value_); }

		static void BindUniform1Int(unsigned int uniformID_, int &value_){ glUniform1i(uniformID_, value_); }

		//OpenGL buffer calls
		static void GenBuffer(unsigned int size_, unsigned int &id_){ glGenBuffers(size_, &id_); }
		static void DeleteBuffer(unsigned int size_, unsigned int &id_){ glDeleteBuffers(size_, &id_); }
		static void BindBuffer(unsigned int type_, unsigned int &id_){ glBindBuffer(type_, id_); }
		static void GetBufferData(unsigned int type_, size_t size_, void* data_, unsigned int usage_){ glBufferData(type_, size_, data_, usage_); }
		static void GetBufferSubData(unsigned int type_, ptrdiff_t offset_, ptrdiff_t size_, void* data_){ glBufferSubData(type_, offset_, size_, data_); }
		static void SetDrawBuffer(unsigned int &id_){ glDrawBuffer(id_); }
		
		//OpenGL VAO calls
		static void GenVertexArrays(unsigned int size_, unsigned int &id_){ glGenVertexArrays(size_, &id_); }
		static void DeleteVertexArrays(unsigned int size_, unsigned int &id_){ glDeleteVertexArrays(size_, &id_); }
		static void BindVertexArrays(unsigned int &id_){ glBindVertexArray(id_); }
		static void EnableVertexAttribArray(unsigned int id_){ glEnableVertexAttribArray(id_); }
		static void VertexAttribPointer(unsigned int id_, unsigned int size_, unsigned int type_, bool normalized_,const unsigned int stride_, const void* offset_){ glVertexAttribPointer(id_, size_, type_, normalized_, stride_, offset_); }
		static void VertexIntAttribPointer(unsigned int id_, unsigned int size_, unsigned int type_, const unsigned int stride_, const void* offset_){ glVertexAttribIPointer(id_, size_, type_, stride_, offset_); }

		//OpenGL frame buffer calls
		static void GenFrameBuffer(unsigned int size_, unsigned int &framebuffer_){ glGenFramebuffers(size_, &framebuffer_); }
		static void DeleteFrameBuffer(unsigned int size_, unsigned int &framebuffer_){ glDeleteFramebuffers(size_, &framebuffer_); }
		static void BindFrameBuffer(unsigned int target_, unsigned int &framebuffer_){ glBindFramebuffer(target_, framebuffer_); }
		static void BlitFrameBuffer(int srcX0, int srcY0, int srcX1, int srcY1, int destX0, int destY0, int destX1, int destY1, unsigned int bits_, unsigned int filter_){ glBlitFramebuffer(srcX0, srcY0, srcX1, srcY1, destX0, destY0, destX1, destY1, bits_, filter_); }
		static void FrameBufferTexuture2D(unsigned int target_, unsigned int atachment_, unsigned int textTarget_, unsigned int texture_, unsigned int level_){ return glFramebufferTexture2D(target_, atachment_, textTarget_, texture_, level_); }
		static unsigned int CheckFrameBufferStatus(unsigned int target_){ return glCheckFramebufferStatus(target_); }
		static void DeleteRenderBuffer(unsigned int size_, unsigned int &renderbuffer){ glDeleteRenderbuffers(size_, &renderbuffer); }
		static void MultisampleTexImage(unsigned int target_, unsigned int sampleSize_, unsigned int inFormat_, unsigned int width_, unsigned int height_, bool fixedSampleLocation_){ glTexImage2DMultisample(target_, sampleSize_, inFormat_, width_, height_, fixedSampleLocation_); }
		
		//OpenGL calls that return a value
		static unsigned int CreateShader(unsigned int type_){ return glCreateShader(type_); }
		static unsigned int CreateProgram(){ return glCreateProgram(); }
		static int GetUniformLocation(unsigned int program_, char* name_ ){ return glGetUniformLocation(program_, name_); }

		//Opengl Texture calls
		static void GenTexture(unsigned int size_, unsigned int &id_){ glGenTextures(size_, &id_); }
		static void DeleteTexture(unsigned int size_, unsigned int &id_){ glDeleteFramebuffers(size_, &id_); }
		static void TexImage(unsigned int target_, unsigned int level_, unsigned int informat_, unsigned int width_, unsigned int height_, int border_, unsigned int format_, unsigned int type_, const void* pixel){ glTexImage2D(target_, level_, informat_, width_, height_, border_, format_, type_, pixel); }
		static void TexParameterInt(unsigned int target_, unsigned int pname_, unsigned int filter_){ glTexParameteri(target_, pname_, filter_); }
		static void TexParameterFloat(unsigned int target_, unsigned int pname_, float param_){ glTexParameterf(target_, pname_, param_); }
		static void GenMipmap(unsigned int target_){ glGenerateMipmap(target_); }

		//OpenGL Draw calls
		static void DrawArrays(unsigned int mode_, int first_, int count_){ glDrawArrays(mode_, first_, count_); }
		static void DrawArrays(unsigned int mode_, int count_, unsigned int type_, const void* indices_){ glDrawElements(mode_, count_, type_, indices_); }
		static void ViewPort(int x_, int y_, int width_, int height_){ glViewport(x_, y_, width_, height_); }
	};
}

#endif //!OPENGL_API_H