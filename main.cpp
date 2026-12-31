#include <cassert>
#include <fstream>
#include <iostream>
#include <random>
#include <utility>
#include <vector>

class Neuron
{
public:
  Neuron(const std::vector<double>& weights, const double bias) : m_weights(weights), m_bias(bias) {}

  static Neuron random(std::size_t input_count)
  {
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<double> parameter(-1.0, 1.0);

    std::vector<double> weights(input_count);
    for (double& weight : weights)
      weight = parameter(generator);

    const double bias = parameter(generator);
    return Neuron(weights, bias);
  }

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

  void randomise()
  {
    static thread_local std::mt19937 generator(std::random_device{}());
    std::uniform_real_distribution<double> parameter(-1.0, 1.0);
    auto adjust = [&](double& value) {
      auto adjustment = parameter(generator);
      if (adjustment < 0.1 && adjustment > -0.1)
      {
        value += adjustment;
      }
    };
    for (auto& weight : m_weights)
    {
      adjust(weight);
    }
    adjust(m_bias);
  };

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

  void randomise_layer()
  {
    for (auto& neuron : m_neurons)
      neuron.randomise();
  }

private:
  std::vector<Neuron> m_neurons;
};

class SimpleNetwork
{
public:
  SimpleNetwork()
  {
    m_layers.push_back(Layer({Neuron::random(1), Neuron::random(1)}));
    m_layers.push_back(Layer(Layer({Neuron::random(2), Neuron::random(2), Neuron::random(2)})));
    m_layers.push_back(Layer(Layer({Neuron::random(3), Neuron::random(3)})));
  };

  std::vector<Layer> m_layers;
};

static double myFunction(const double x)
{
  // y=ax + c
  const double a = -1;
  const double c = 10;

  return (a * x) + c;
}

int main()
{
  SimpleNetwork network;
  auto& layer_1 = network.m_layers[0];
  auto& layer_2 = network.m_layers[1];
  auto& layer_3 = network.m_layers[2];

  std::ofstream first("initial.txt");
  double fitness = 0;
  for (double input = 0; input < 10;)
  {
    auto layer_results = layer_1.calculate({input});
    layer_results = layer_2.calculate(layer_results);
    layer_results = layer_3.calculate(layer_results);
    double result = 0;
    for (const auto& res : layer_results)
      result += res;
    first << input << "," << result << std::endl;

    fitness += std::abs(result - myFunction(input));
    input += 0.1;
  }

  std::cout << "Initial fitness: " << fitness << std::endl;
}
