#include <cassert>
#include <cmath>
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

    // Rectified linear unit - Allows bends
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

  void randomise()
  {
    for (auto& neuron : m_neurons)
      neuron.randomise();
  }

  std::vector<Neuron> m_neurons;
};

#define INPUTS (m_layers.back().m_neurons.empty() ? 1 : m_layers.back().m_neurons.size())
#define NEURON Neuron::random(INPUTS)

class SimpleNetwork
{
public:
  SimpleNetwork()
  {
    m_layers.push_back(Layer({Neuron::random(1), Neuron::random(1)}));
    m_layers.push_back(Layer({NEURON, NEURON, NEURON, NEURON, NEURON, NEURON, NEURON, NEURON}));
    m_layers.push_back(Layer({NEURON, NEURON, NEURON, NEURON, NEURON}));
  }

  double calculate(double input) const
  {
    std::vector<double> results{input};
    for (const auto& layer : m_layers)
      results = layer.calculate(results);

    double output = 0;
    for (double result : results)
      output += result;

    return output;
  }

  void randomise()
  {
    for (auto& layer : m_layers)
      layer.randomise();
  }

  std::vector<Layer> m_layers;
};

static double myFunction(const double x)
{
  // 3sin(x) +4
  return 3 * std::sin(x) + 4;

  // // ax^{2}+bx+c
  // const double a = 0.1;
  // const double b = 0;
  // const double c = 0;
  // return a * x * x + b * x + c;

  // // y=ax + c
  // const double a = -1;
  // const double c = 10;
  //
  // return (a * x) + c;
}

double calc_total_distance(const SimpleNetwork& network)
{
  double distance = 0;
  for (int i = 0; i <= 100; ++i)
    distance += std::abs(network.calculate(i / 10.0) - myFunction(i / 10.0));

  return distance;
}

int main()
{
  SimpleNetwork best_network;

  // Initial state
  std::ofstream initial_result("initial.txt");
  for (int i = 0; i <= 100; ++i)
    initial_result << i / 10.0 << ',' << best_network.calculate(i / 10.0) << '\n';

  double best_fitness = calc_total_distance(best_network);
  std::cout << "Initial fitness: " << best_fitness << '\n';

  // Generate 100 networks
  std::vector<SimpleNetwork> networks(100);
  std::vector<double> fitnesses(networks.size());

  // Run genetic selection
  for (int i = 0; i < 1000; ++i)
  {
    #pragma omp parallel for
    for (std::size_t j = 0; j < networks.size(); ++j)
      fitnesses[j] = calc_total_distance(networks[j]);

    // Find the best
    for (std::size_t j = 0; j < networks.size(); ++j)
    {
      const double fitness = fitnesses[j];
      if (fitness < best_fitness)
      {
        best_network = networks[j];
        best_fitness = fitness;
      }
    }

    #pragma omp parallel for
    for (std::size_t j = 0; j < networks.size(); ++j)
    {
      networks[j] = best_network;
      networks[j].randomise();
    }
    std::cout << "Iteration: " << i << " Best fitness: " << best_fitness << '\n';
  }

  std::ofstream best("best.txt");
  for (int i = 0; i <= 100; ++i)
    best << i / 10.0 << ',' << best_network.calculate(i / 10.0) << '\n';
  std::cout << "Best fitness: " << best_fitness << '\n';
}
