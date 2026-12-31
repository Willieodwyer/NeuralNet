#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

class Neuron
{
public:
  Neuron(const std::vector<double>& weights, const double bias) : m_weights(weights), m_bias(bias) {}

  double calculate(const std::vector<double>& inputs) const
  {
    if (inputs.size() != m_weights.size())
    {
      assert(false);
      return 0;
    }

    double sum = 0.0;
    for (int i = 0; i < inputs.size(); ++i)
    {
      sum += inputs[i] * m_weights[i];
    }

    sum += m_bias;

    if (sum < 0)
      return 0;

    return sum;
  }

private:
  std::vector<double> m_weights;
  double m_bias = 0;
};

class Layer
{
public:
  Layer(std::vector<Neuron> neurons) : m_neurons(std::move(neurons)) {}

  auto calculate(const std::vector<double>& inputs) const
  {
    std::vector<double> results;
    results.reserve(m_neurons.size());

    for (const auto& neuron : m_neurons)
      results.push_back(neuron.calculate(inputs));

    return results;
  }

private:
  std::vector<Neuron> m_neurons;
};

static double myFunction(const int x)
{
  // y=ax + c
  const double a = -1;
  const double c = 10;

  return (a * x) + c;
}

int main()
{
  auto layer_1 = Layer({Neuron({1.0}, 1), Neuron({2.0}, 1)});
  auto layer_2 = Layer({Neuron({1.0, 2.0}, 1), Neuron({1.0, 1.0}, -1), Neuron({3.0, 1.0}, -10)});
  auto layer_3 = Layer({Neuron({1.0, 2.0, 0.1}, 1), Neuron({1.0, 1.0, 0.7}, -1)});

  for (double input = 0; input < 10;)
  {
    auto layer_results = layer_1.calculate({input});
    layer_results = layer_2.calculate(layer_results);
    layer_results = layer_3.calculate(layer_results);
    double result = 0;
    for (const auto& res : layer_results)
      result += res;
    std::cout << input << "," << result << std::endl;

    input += 0.1;
  }
}
