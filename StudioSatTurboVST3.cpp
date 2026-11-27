// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com

// El encabezado de componente único debe incluirse antes que cualquier otro del SDK.
#include "public.sdk/source/vst/vstsinglecomponenteffect.h"

#include "StudioSatTurbo.h"

#include "base/source/fstreamer.h"
#include "pluginterfaces/base/ustring.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/vstspeaker.h"
#include "public.sdk/source/main/pluginfactory.h"

#include <cstdio>

namespace alientos {

using namespace Steinberg;
using namespace Steinberg::Vst;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static const FUID kStudioSatTurboUID(0x414C5354, 0x41533854, 0x53543854, 0x55524F31);

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
class StudioSatTurboVST3 : public SingleComponentEffect
{
public:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    StudioSatTurboVST3();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    ~StudioSatTurboVST3() override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    static FUnknown* createInstance(void* context);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API initialize(FUnknown* context) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API terminate() override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API setActive(TBool state) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API setupProcessing(ProcessSetup& newSetup) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API setBusArrangements(SpeakerArrangement* inputs, int32 numIns,
                                          SpeakerArrangement* outputs, int32 numOuts) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API canProcessSampleSize(int32 symbolicSampleSize) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    uint32 PLUGIN_API getTailSamples() override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    uint32 PLUGIN_API getLatencySamples() override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API process(ProcessData& data) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API getParamStringByValue(ParamID tag, ParamValue valueNormalized,
                                             String128 string) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API setState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API getState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API setEditorState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API getEditorState(IBStream* state) override;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult PLUGIN_API setParamNormalized(ParamID tag, ParamValue value) override;

private:
    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult saveState(IBStream* state);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    tresult loadState(IBStream* state);

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    void syncDSPParameters();

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    StudioSatTurboDSP dsp_;

    // Creado por Israel Torres
    // El día 27/11/2026 08:56
    // alientostd@gmail.com
    Parameter* parameters_[StudioSatTurboDSP::kParamCount];
};

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboVST3::StudioSatTurboVST3()
{
    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
        parameters_[i] = nullptr;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboVST3::~StudioSatTurboVST3()
{
    dsp_.release();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
FUnknown* StudioSatTurboVST3::createInstance(void*)
{
    return static_cast<IAudioProcessor*>(new StudioSatTurboVST3());
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::initialize(FUnknown* context)
{
    if (parameters_[0] != nullptr)
        return kResultOk;

    const tresult result = SingleComponentEffect::initialize(context);
    if (result != kResultOk)
        return result;

    if (addAudioInput(STR16("Input"), SpeakerArr::kStereo) == nullptr)
        return kResultFalse;
    if (addAudioOutput(STR16("Output"), SpeakerArr::kStereo) == nullptr)
        return kResultFalse;

    RangeParameter* warm = new RangeParameter(
        STR16("Warm"), StudioSatTurboDSP::kWarm, STR16("%"), 0.0, 100.0, 0.0, 100,
        ParameterInfo::kCanAutomate);
    warm->setPrecision(0);
    parameters.addParameter(warm);
    parameters_[StudioSatTurboDSP::kWarm] = warm;

    RangeParameter* cold = new RangeParameter(
        STR16("Cold"), StudioSatTurboDSP::kCold, STR16("%"), 0.0, 100.0, 0.0, 100,
        ParameterInfo::kCanAutomate);
    cold->setPrecision(0);
    parameters.addParameter(cold);
    parameters_[StudioSatTurboDSP::kCold] = cold;

    RangeParameter* highPass = new RangeParameter(
        STR16("High Pass"), StudioSatTurboDSP::kHighPass, STR16("%"), 0.0, 100.0, 0.0, 100,
        ParameterInfo::kCanAutomate);
    highPass->setPrecision(0);
    parameters.addParameter(highPass);
    parameters_[StudioSatTurboDSP::kHighPass] = highPass;

    RangeParameter* lowPass = new RangeParameter(
        STR16("Low Pass"), StudioSatTurboDSP::kLowPass, STR16("%"), 0.0, 100.0, 0.0, 100,
        ParameterInfo::kCanAutomate);
    lowPass->setPrecision(0);
    parameters.addParameter(lowPass);
    parameters_[StudioSatTurboDSP::kLowPass] = lowPass;

    // Modificado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    // Modificado por Israel Torres
    // El día 27/11/2026 11:22
    // alientostd@gmail.com
    RangeParameter* output = new RangeParameter(
        STR16("Output (dB)"), StudioSatTurboDSP::kOutputGain, STR16("dB"), -6.0, 6.0, 0.0, 12,
        ParameterInfo::kCanAutomate);
    output->setPrecision(0);
    parameters.addParameter(output);
    parameters_[StudioSatTurboDSP::kOutputGain] = output;

    syncDSPParameters();
    return kResultOk;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::terminate()
{
    dsp_.release();

    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
        parameters_[i] = nullptr;

    return SingleComponentEffect::terminate();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::setActive(TBool state)
{
    if (state)
    {
        double sampleRate = processSetup.sampleRate;
        if (!(sampleRate > 0.0))
            sampleRate = 44100.0;
        if (!dsp_.prepare(sampleRate))
            return kResultFalse;
    }
    else
    {
        dsp_.release();
    }

    return SingleComponentEffect::setActive(state);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::setupProcessing(ProcessSetup& newSetup)
{
    const tresult result = SingleComponentEffect::setupProcessing(newSetup);
    if (result != kResultOk)
        return result;

    if (!dsp_.prepare(newSetup.sampleRate))
        return kResultFalse;

    return kResultOk;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::setBusArrangements(SpeakerArrangement* inputs, int32 numIns,
                                                           SpeakerArrangement* outputs,
                                                           int32 numOuts)
{
    if (numIns != 1 || numOuts != 1 || inputs == nullptr || outputs == nullptr)
        return kResultFalse;

    if (outputs[0] != SpeakerArr::kStereo)
        return kResultFalse;

    if (inputs[0] != SpeakerArr::kMono && inputs[0] != SpeakerArr::kStereo)
        return kResultFalse;

    return SingleComponentEffect::setBusArrangements(inputs, numIns, outputs, numOuts);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::canProcessSampleSize(int32 symbolicSampleSize)
{
    if (symbolicSampleSize == kSample32 || symbolicSampleSize == kSample64)
        return kResultTrue;
    return kResultFalse;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
uint32 PLUGIN_API StudioSatTurboVST3::getTailSamples()
{
    return static_cast<uint32>(dsp_.tailFrames());
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
uint32 PLUGIN_API StudioSatTurboVST3::getLatencySamples()
{
    return static_cast<uint32>(dsp_.latencyFrames());
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::process(ProcessData& data)
{
    if (data.symbolicSampleSize != kSample32 && data.symbolicSampleSize != kSample64)
        return kResultFalse;

    if (data.numSamples <= 0)
        return kResultOk;

    if (data.inputParameterChanges != nullptr)
    {
        const int32 parameterCount = data.inputParameterChanges->getParameterCount();
        for (int32 i = 0; i < parameterCount; ++i)
        {
            IParamValueQueue* queue = data.inputParameterChanges->getParameterData(i);
            if (queue == nullptr)
                continue;

            const int32 pointCount = queue->getPointCount();
            if (pointCount <= 0)
                continue;

            int32 sampleOffset = 0;
            ParamValue value = 0.0;
            if (queue->getPoint(pointCount - 1, sampleOffset, value) == kResultTrue)
            {
                const ParamID id = queue->getParameterId();
                if (id < static_cast<ParamID>(StudioSatTurboDSP::kParamCount))
                    setParamNormalized(id, value);
            }
        }
    }

    syncDSPParameters();

    if (data.symbolicSampleSize == kSample32)
    {
        const float* inputLeft = nullptr;
        const float* inputRight = nullptr;
        if (data.numInputs > 0 && data.inputs != nullptr)
        {
            const AudioBusBuffers& inputBus = data.inputs[0];
            if (inputBus.channelBuffers32 != nullptr && inputBus.numChannels > 0)
            {
                inputLeft = inputBus.channelBuffers32[0];
                if (inputBus.numChannels > 1)
                    inputRight = inputBus.channelBuffers32[1];
                if (inputRight == nullptr)
                    inputRight = inputLeft;
            }
        }

        float* outputLeft = nullptr;
        float* outputRight = nullptr;
        if (data.numOutputs > 0 && data.outputs != nullptr)
        {
            AudioBusBuffers& outputBus = data.outputs[0];
            if (outputBus.channelBuffers32 != nullptr && outputBus.numChannels > 0)
            {
                outputLeft = outputBus.channelBuffers32[0];
                if (outputBus.numChannels > 1)
                    outputRight = outputBus.channelBuffers32[1];
            }
            outputBus.silenceFlags = 0;
        }

        dsp_.process(inputLeft, inputRight, outputLeft, outputRight, data.numSamples);
        return kResultOk;
    }

    const double* inputLeft = nullptr;
    const double* inputRight = nullptr;
    if (data.numInputs > 0 && data.inputs != nullptr)
    {
        const AudioBusBuffers& inputBus = data.inputs[0];
        if (inputBus.channelBuffers64 != nullptr && inputBus.numChannels > 0)
        {
            inputLeft = inputBus.channelBuffers64[0];
            if (inputBus.numChannels > 1)
                inputRight = inputBus.channelBuffers64[1];
            if (inputRight == nullptr)
                inputRight = inputLeft;
        }
    }

    double* outputLeft = nullptr;
    double* outputRight = nullptr;
    if (data.numOutputs > 0 && data.outputs != nullptr)
    {
        AudioBusBuffers& outputBus = data.outputs[0];
        if (outputBus.channelBuffers64 != nullptr && outputBus.numChannels > 0)
        {
            outputLeft = outputBus.channelBuffers64[0];
            if (outputBus.numChannels > 1)
                outputRight = outputBus.channelBuffers64[1];
        }
        outputBus.silenceFlags = 0;
    }

    dsp_.process64(inputLeft, inputRight, outputLeft, outputRight, data.numSamples);
    return kResultOk;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::getParamStringByValue(ParamID tag,
                                                              ParamValue valueNormalized,
                                                              String128 string)
{
    if (tag >= static_cast<ParamID>(StudioSatTurboDSP::kParamCount) ||
        parameters_[tag] == nullptr)
        return kResultFalse;

    const double plain = parameters_[tag]->toPlain(valueNormalized);
    char text[128];

    if (tag == static_cast<ParamID>(StudioSatTurboDSP::kHighPass))
    {
        if (plain <= 0.0)
            std::snprintf(text, sizeof(text), "Off");
        else
            std::snprintf(text, sizeof(text), "%.0f (%.0f Hz)", plain,
                          StudioSatTurboDSP::highPassFrequency(plain));
    }
    else if (tag == static_cast<ParamID>(StudioSatTurboDSP::kLowPass))
    {
        if (plain <= 0.0)
            std::snprintf(text, sizeof(text), "Off");
        else
            std::snprintf(text, sizeof(text), "%.0f (%.0f Hz)", plain,
                          StudioSatTurboDSP::lowPassFrequency(plain));
    }
    else if (tag == static_cast<ParamID>(StudioSatTurboDSP::kOutputGain))
    {
        // Modificado por Israel Torres
        // El día 27/11/2026 09:09
        // alientostd@gmail.com
        // Modificado por Israel Torres
        // El día 27/11/2026 11:22
        // alientostd@gmail.com
        if (plain > 0.0)
            std::snprintf(text, sizeof(text), "+%.0f dB", plain);
        else
            std::snprintf(text, sizeof(text), "%.0f dB", plain);
    }
    else
    {
        std::snprintf(text, sizeof(text), "%.0f %%", plain);
    }

    UString128 result;
    result.fromAscii(text);
    result.copyTo(string, 128);
    return kResultTrue;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::setState(IBStream* state)
{
    return loadState(state);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::getState(IBStream* state)
{
    return saveState(state);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::setEditorState(IBStream* state)
{
    return loadState(state);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::getEditorState(IBStream* state)
{
    return saveState(state);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult PLUGIN_API StudioSatTurboVST3::setParamNormalized(ParamID tag, ParamValue value)
{
    if (tag >= static_cast<ParamID>(StudioSatTurboDSP::kParamCount))
        return kResultFalse;

    Parameter* parameter = parameters_[tag];
    if (parameter == nullptr)
        return kResultFalse;

    const ParamValue plainValue = parameter->toPlain(value);
    const ParamValue normalizedValue = parameter->toNormalized(plainValue);
    return SingleComponentEffect::setParamNormalized(tag, normalizedValue);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult StudioSatTurboVST3::saveState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    // Modificado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    if (!streamer.writeInt32(2))
        return kResultFalse;

    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
    {
        const ParamValue value = (parameters_[i] != nullptr) ? parameters_[i]->getNormalized() : 0.0;
        if (!streamer.writeDouble(value))
            return kResultFalse;
    }

    return kResultTrue;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
tresult StudioSatTurboVST3::loadState(IBStream* state)
{
    if (state == nullptr)
        return kResultFalse;

    IBStreamer streamer(state, kLittleEndian);
    int32 version = 0;
    if (!streamer.readInt32(version))
        return kResultFalse;

    // Modificado por Israel Torres
    // El día 27/11/2026 09:09
    // alientostd@gmail.com
    if (version != 1 && version != 2)
        return kResultFalse;

    const int count = (version == 1) ? 4 : StudioSatTurboDSP::kParamCount;
    for (int i = 0; i < count; ++i)
    {
        double value = 0.0;
        if (!streamer.readDouble(value))
            return kResultFalse;
        if (parameters_[i] != nullptr)
            setParamNormalized(static_cast<ParamID>(i), value);
    }

    if (version == 1 && parameters_[StudioSatTurboDSP::kOutputGain] != nullptr)
        setParamNormalized(StudioSatTurboDSP::kOutputGain,
                           parameters_[StudioSatTurboDSP::kOutputGain]->toNormalized(0.0));

    syncDSPParameters();
    return kResultTrue;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboVST3::syncDSPParameters()
{
    for (int i = 0; i < StudioSatTurboDSP::kParamCount; ++i)
    {
        if (parameters_[i] != nullptr)
            dsp_.setParam(i, parameters_[i]->toPlain(parameters_[i]->getNormalized()));
    }
}

} // namespace alientos

using namespace Steinberg::Vst;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool InitModule()
{
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool DeinitModule()
{
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 27/11/2026 11:22
// alientostd@gmail.com
BEGIN_FACTORY_DEF("Aliento Studio", "", "")
    DEF_CLASS2(INLINE_UID_FROM_FUID(alientos::kStudioSatTurboUID), PClassInfo::kManyInstances,
               kVstAudioEffectClass, "Studio Sat Turbo", 0, "Fx", "1.1.2", kVstVersionString,
               alientos::StudioSatTurboVST3::createInstance)
END_FACTORY
