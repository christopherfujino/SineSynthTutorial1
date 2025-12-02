#pragma once

#include <JuceHeader.h>

//==============================================================================
class MainContentComponent : public juce::AudioAppComponent {
public:
  MainContentComponent() {
    addAndMakeVisible(frequencySlider);
    frequencySlider.setRange(50.0, 5000.0);
    frequencySlider.setSkewFactorFromMidPoint(500.0); // [4]
    frequencySlider.onValueChange = [this] {
      if (currentSampleRate > 0.0)
        updateAngleDelta();
    };

    setSize(600, 100);
    setAudioChannels(0, 2); // no inputs, two outputs
  }

  ~MainContentComponent() override { shutdownAudio(); }

  void resized() override {
    frequencySlider.setBounds(10, 10, getWidth() - 20, 20);
  }

  void updateAngleDelta() {
    auto cyclesPerSample =
        frequencySlider.getValue() / currentSampleRate;                   // [2]
    angleDelta = cyclesPerSample * 2.0 * juce::MathConstants<double>::pi; // [3]
  }

  void prepareToPlay(int, double sampleRate) override {
    currentSampleRate = sampleRate;
    updateAngleDelta();
  }

  void releaseResources() override {}

  void
  getNextAudioBlock(const juce::AudioSourceChannelInfo &bufferToFill) override {
    auto level = 0.125f;
    auto *leftBuffer =
        bufferToFill.buffer->getWritePointer(0, bufferToFill.startSample);
    auto *rightBuffer =
        bufferToFill.buffer->getWritePointer(1, bufferToFill.startSample);

    for (auto sample = 0; sample < bufferToFill.numSamples; ++sample) {
      auto currentSample = (float)std::sin(currentAngle);
      currentAngle += angleDelta;
      leftBuffer[sample] = currentSample * level;
      rightBuffer[sample] = currentSample * level;
    }
  }

private:
  juce::Slider frequencySlider;
  double currentSampleRate = 0.0, currentAngle = 0.0, angleDelta = 0.0; // [1]

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MainContentComponent)
};
