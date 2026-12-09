#pragma once
#include <random>
#include <type_traits>

namespace NtshEngn {

	template <typename T>
	class Random {
	public:
		using MT19937 = std::conditional_t<sizeof(T) <= 4, std::mt19937, std::mt19937_64>;
		using UniformDistribution = std::conditional_t<std::is_integral_v<T>, std::uniform_int_distribution<T>, std::uniform_real_distribution<T>>;

		Random() {
			m_seed = std::random_device{}();
			m_generator = MT19937(m_seed);
		}

		Random(uint32_t seed) {
			m_seed = seed;
			m_generator = MT19937(m_seed);
		}

		T operator()() {
			return UniformDistribution()(m_generator);
		}

		T operator()(T min, T max) {
			return UniformDistribution(min, max)(m_generator);
		}

		void setSeed(uint32_t seed) {
			m_seed = seed;
			m_generator.seed(m_seed);
		}

		uint32_t getSeed() {
			return m_seed;
		}

	private:
		MT19937 m_generator;
		uint32_t m_seed;
	};

}
