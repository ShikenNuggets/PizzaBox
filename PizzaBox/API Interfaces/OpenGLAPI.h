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
		static OpenGLAPI* GetInstance();

		//Destroy unwanted compiler generated constructors, destructor and assignment operators 
		OpenGLAPI(const OpenGLAPI&) = delete;
		OpenGLAPI(OpenGLAPI&&) = delete;
		OpenGLAPI& operator=(const OpenGLAPI&) = delete;
		OpenGLAPI& operator=(OpenGLAPI&&) = delete;
	private:
		OpenGLAPI();
		~OpenGLAPI();

		static std::unique_ptr<OpenGLAPI> instance;
		friend std::default_delete<OpenGLAPI>;

		bool Initalize() override;

		void CullFace(unsigned int face_){ glCullFace(face_); }
		void FrontFace(unsigned int face_){ glFrontFace(face_); }
		void Enable(unsigned int caps_){ glEnable(caps_); }
		void Disable(unsigned int caps_){ glDisable(caps_); }
		void ClearBit(unsigned int bits_){ glClear(bits_); }
		void SetClearColor(float r_, float g_, float b_, float a_) { glClearColor(r_, g_, b_, a_); }
		
		//Opengl shader code
		void ShaderSource(unsigned int shader_, unsigned int count_, const char* text_, const int* length_){ glShaderSource(shader_, count_, &text_, length_); }
		void CompileShader(unsigned int shader_){ glCompileShader(shader_); }

		void GetShaderiv(unsigned int shader_, unsigned int pname_,int &data_){ glGetShaderiv(shader_, pname_, &data_); }
		void GetProgramiv(unsigned int shader_, unsigned int pname_, int &data_){ glGetProgramiv(shader_, pname_, &data_); }
		
		//Use reference of variable to return a value
		void GetActiveUniform(unsigned int shader_, unsigned int &index_, int maxLength_, int &length_, int &size_, unsigned int &type_, char* name_){ glGetActiveUniform(shader_, index_, maxLength_, &length_, &size_, &type_, name_); }
		void GetProgramInfoLog(unsigned int program_, int &size_, std::string &log){ glGetProgramInfoLog(program_, size_, &size_, &log[0]); }

		void AttachShader(unsigned int program_, unsigned int shader_){ glAttachShader(program_, shader_); }
		void LinkShader(unsigned int shader_){ glLinkProgram(shader_); }
		void DeleteProgram(unsigned int program_){ glDeleteProgram(program_); }
		void DeleteShader(unsigned int shader_){ glDeleteShader(shader_); }
		void DetachShader(unsigned int program_, unsigned int shader_){ glDetachShader(program_, shader_); }
		void UseProgarm(unsigned int program_){ glUseProgram(program_); }

		//Opengl uniform bind functions
		void BindUniform1Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform1fv(uniformID_, count, &value_); }
		void BindUniform2Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform2fv(uniformID_, count, &value_); }
		void BindUniform3Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform3fv(uniformID_, count, &value_); }
		void BindUniform4Float(unsigned int uniformID_, unsigned int count, float &value_){ glUniform4fv(uniformID_, count, &value_); }

		void BindUniformMatrix3(unsigned int uniformID_, unsigned int count, bool tranpose_, float &value_){ glUniformMatrix3fv(uniformID_, count, tranpose_, &value_); }
		void BindUniformMatrix4(unsigned int uniformID_, unsigned int count, bool tranpose_, float &value_){ glUniformMatrix4fv(uniformID_, count, tranpose_, &value_); }

		void ActiveTexture(int value_){ glActiveTexture(value_); }
		void BindTexture(unsigned int target_,unsigned int value_){ glBindTexture(target_, value_); }

		void BindUniform1Int(unsigned int uniformID_, int &value_){ glUniform1i(uniformID_, value_); }

		//OpenGL buffer calls
		void GenBuffer(unsigned int size_, unsigned int &id_){ glGenBuffers(size_, &id_); }
		void DeleteBuffer(unsigned int size_, unsigned int &id_){ glDeleteBuffers(size_, &id_); }
		void BindBuffer(unsigned int type_, unsigned int &id_){ glBindBuffer(type_, id_); }
		void GetBufferData(unsigned int type_, size_t size_, void* data_, unsigned int usage_){ glBufferData(type_, size_, data_, usage_); }
		void GetBufferSubData(unsigned int type_, ptrdiff_t offset_, ptrdiff_t size_, void* data_){ glBufferSubData(type_, offset_, size_, data_); }
		void SetDrawBuffer(unsigned int &id_){ glDrawBuffer(id_); }
		
		//OpenGL VAO calls
		void GenVertexArrays(unsigned int size_, unsigned int &id_){ glGenVertexArrays(size_, &id_); }
		void DeleteVertexArrays(unsigned int size_, unsigned int &id_){ glDeleteVertexArrays(size_, &id_); }
		void BindVertexArrays(unsigned int &id_){ glBindVertexArray(id_); }
		void EnableVertexAttribArray(unsigned int id_){ glEnableVertexAttribArray(id_); }
		void VertexAttribPointer(unsigned int id_, unsigned int size_, unsigned int type_, bool normalized_,const unsigned int stride_, const void* offset_){ glVertexAttribPointer(id_, size_, type_, normalized_, stride_, offset_); }
		void VertexIntAttribPointer(unsigned int id_, unsigned int size_, unsigned int type_, const unsigned int stride_, const void* offset_){ glVertexAttribIPointer(id_, size_, type_, stride_, offset_); }

		//OpenGL frame buffer calls
		void GenFrameBuffer(unsigned int size_, unsigned int &framebuffer_){ glGenFramebuffers(size_, &framebuffer_); }
		void DeleteFrameBuffer(unsigned int size_, unsigned int &framebuffer_){ glDeleteFramebuffers(size_, &framebuffer_); }
		void BindFrameBuffer(unsigned int target_, unsigned int &framebuffer_){ glBindFramebuffer(target_, framebuffer_); }
		void BlitFrameBuffer(int srcX0, int srcY0, int srcX1, int srcY1, int destX0, int destY0, int destX1, int destY1, unsigned int bits_, unsigned int filter_){ glBlitFramebuffer(srcX0, srcY0, srcX1, srcY1, destX0, destY0, destX1, destY1, bits_, filter_); }
		void FrameBufferTexuture2D(unsigned int target_, unsigned int atachment_, unsigned int textTarget_, unsigned int texture_, unsigned int level_){ return glFramebufferTexture2D(target_, atachment_, textTarget_, texture_, level_); }
		unsigned int CheckFrameBufferStatus(unsigned int target_){ return glCheckFramebufferStatus(target_); }
		void DeleteRenderBuffer(unsigned int size_, unsigned int &renderbuffer){ glDeleteRenderbuffers(size_, &renderbuffer); }
		void MultisampleTexImage(unsigned int target_, unsigned int sampleSize_, unsigned int inFormat_, unsigned int width_, unsigned int height_, bool fixedSampleLocation_){ glTexImage2DMultisample(target_, sampleSize_, inFormat_, width_, height_, fixedSampleLocation_); }
		
		//OpenGL calls that return a value
		unsigned int CreateShader(unsigned int type_){ return glCreateShader(type_); }
		unsigned int CreateProgram(){ return glCreateProgram(); }
		int GetUniformLocation(unsigned int program_, char* name_ ){ return glGetUniformLocation(program_, name_); }

		//Opengl Texture calls
		void GenTexture(unsigned int size_, unsigned int &id_){ glGenTextures(size_, &id_); }
		void DeleteTexture(unsigned int size_, unsigned int &id_){ glDeleteFramebuffers(size_, &id_); }
		void TexImage(unsigned int target_, unsigned int level_, unsigned int informat_, unsigned int width_, unsigned int height_, int border_, unsigned int format_, unsigned int type_, const void* pixel){ glTexImage2D(target_, level_, informat_, width_, height_, border_, format_, type_, pixel); }
		void TexParameterInt(unsigned int target_, unsigned int pname_, unsigned int filter_){ glTexParameteri(target_, pname_, filter_); }
		void TexParameterFloat(unsigned int target_, unsigned int pname_, float param_){ glTexParameterf(target_, pname_, param_); }
		void GenMipmap(unsigned int target_){ glGenerateMipmap(target_); }

		//OpenGL Draw calls
		void DrawArrays(unsigned int mode_, int first_, int count_){ glDrawArrays(mode_, first_, count_); }
		void DrawArrays(unsigned int mode_, int count_, unsigned int type_, const void* indices_){ glDrawElements(mode_, count_, type_, indices_); }
		void ViewPort(int x_, int y_, int width_, int height_){ glViewport(x_, y_, width_, height_); }
	};
}

#endif //!OPENGL_API_H