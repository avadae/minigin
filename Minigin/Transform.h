#ifndef MINIGIN_TRANSFORM_H
#define MINIGIN_TRANSFORM_H
#include <glm/glm.hpp>

namespace dae
{
	class Transform final
	{
	public:
		[[nodiscard]] const glm::vec3& GetPosition() const { return m_position; }
		void SetPosition(float x, float y, float z = 0);
		void SetPosition(const glm::vec3& position);
	private:
		glm::vec3 m_position;
	};
}
#endif // MINIGIN_TRANSFORM_H
