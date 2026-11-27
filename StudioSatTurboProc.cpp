// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com

#include "StudioSatTurbo.h"

#include <cmath>

#if defined(__SSE2__)
#include <xmmintrin.h>
#endif

namespace alientos {

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kPi = 3.14159265358979323846;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kWarmBias = 0.35;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kWarmDriveMax = 4.0;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kColdDriveMax = 2.5;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kColdHardMax = 0.55;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kReferenceLevel = 0.25;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kHighShelfFreq = 5000.0;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kHighShelfGain = 2.5;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kDcBlockFreq = 20.0;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kWarmLpFreq = 30000.0;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kButterQ1 = 0.541196100146197;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kButterQ2 = 1.306562964876377;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr double kShelfQ = 0.707106781186548;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
static constexpr int kCurveSteps = 64;

// Creado por Israel Torres
// El día 27/11/2026 09:09
// alientostd@gmail.com
static constexpr double kOutputGainMin = -6.0;

// Creado por Israel Torres
// El día 27/11/2026 09:09
// alientostd@gmail.com
static constexpr double kOutputGainMax = 6.0;

// Creado por Israel Torres
// El día 27/11/2026 09:15
// alientostd@gmail.com
// Modificado por Israel Torres
// El día 27/11/2026 11:22
// alientostd@gmail.com
static constexpr double kOutputGainStep = 1.0;

// Creado por Israel Torres
// El día 27/11/2026 09:09
// alientostd@gmail.com
static constexpr double kGainSmoothTime = 0.02;

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboDSP::Biquad::Biquad()
    : b0(1.0)
    , b1(0.0)
    , b2(0.0)
    , a1(0.0)
    , a2(0.0)
    , z1(0.0)
    , z2(0.0)
{
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::Biquad::clear()
{
    z1 = 0.0;
    z2 = 0.0;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboDSP::StudioSatTurboDSP()
    : sampleRate_(44100.0)
    , prepared_(false)
    , warmActive_(false)
    , coldActive_(false)
    , hpActive_(false)
    , lpActive_(false)
    , warmDrive_(1.0)
    , warmMix_(0.0)
    , warmComp_(1.0)
    , warmBiasShape_(softClip(kWarmBias))
    , warmDcR_(0.0)
    , warmLpCoef_(0.0)
    , coldDrive_(1.0)
    , coldMix_(0.0)
    , coldComp_(1.0)
    , coldHard_(0.0)
    , outputGain_(1.0)
    , outputGainTarget_(1.0)
    , outputGainCoef_(0.0)
{
    params_[kWarm] = 0.0;
    params_[kCold] = 0.0;
    params_[kHighPass] = 0.0;
    params_[kLowPass] = 0.0;
    params_[kOutputGain] = 0.0;

    warmDcX_[0] = 0.0;
    warmDcX_[1] = 0.0;
    warmDcY_[0] = 0.0;
    warmDcY_[1] = 0.0;
    warmLp_[0] = 0.0;
    warmLp_[1] = 0.0;

    for (int i = 0; i < kFirTaps; ++i)
        fir_[i] = 0.0;
    for (int i = 0; i < kFirHistory; ++i)
    {
        upHistoryL_[i] = 0.0;
        upHistoryR_[i] = 0.0;
        downHistoryL_[i] = 0.0;
        downHistoryR_[i] = 0.0;
    }

    designFir();
    updateDerived();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
StudioSatTurboDSP::~StudioSatTurboDSP()
{
    release();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool StudioSatTurboDSP::prepare(double sampleRate)
{
    if (!(sampleRate > 0.0))
        return false;

    sampleRate_ = sampleRate;
    prepared_ = true;
    designFir();
    updateDerived();
    reset();
    return true;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::release()
{
    prepared_ = false;
    reset();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::reset()
{
    for (int i = 0; i < 2; ++i)
    {
        hpL_[i].clear();
        hpR_[i].clear();
        lpL_[i].clear();
        lpR_[i].clear();
        warmDcX_[i] = 0.0;
        warmDcY_[i] = 0.0;
        warmLp_[i] = 0.0;
    }

    preL_.clear();
    preR_.clear();
    deL_.clear();
    deR_.clear();

    for (int i = 0; i < kFirHistory; ++i)
    {
        upHistoryL_[i] = 0.0;
        upHistoryR_[i] = 0.0;
        downHistoryL_[i] = 0.0;
        downHistoryR_[i] = 0.0;
    }

    outputGain_ = outputGainTarget_;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::setParam(int index, double value)
{
    if (index < 0 || index >= kParamCount)
        return;

    if (!(value == value))
        return;

    // Modificado por Israel Torres
    // El día 27/11/2026 09:15
    // alientostd@gmail.com
    if (index == kOutputGain)
    {
        value = std::floor(value / kOutputGainStep + 0.5) * kOutputGainStep;
        if (value < kOutputGainMin)
            value = kOutputGainMin;
        else if (value > kOutputGainMax)
            value = kOutputGainMax;
    }
    else
    {
        value = std::floor(value + 0.5);
        if (value < 0.0)
            value = 0.0;
        else if (value > 100.0)
            value = 100.0;
    }

    if (params_[index] == value)
        return;

    params_[index] = value;
    updateDerived();
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::param(int index) const
{
    if (index < 0 || index >= kParamCount)
        return 0.0;
    return params_[index];
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
bool StudioSatTurboDSP::isPrepared() const
{
    return prepared_;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::sampleRate() const
{
    return sampleRate_;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
int StudioSatTurboDSP::tailFrames() const
{
    return 32;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
int StudioSatTurboDSP::latencyFrames() const
{
    return kFirTaps / 2;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::highPassFrequency(double slider)
{
    if (slider < 0.0)
        slider = 0.0;
    else if (slider > 100.0)
        slider = 100.0;
    return 20.0 * std::pow(40.0, slider / 100.0);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::lowPassFrequency(double slider)
{
    if (slider < 0.0)
        slider = 0.0;
    else if (slider > 100.0)
        slider = 100.0;
    return 20000.0 * std::pow(0.1, slider / 100.0);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::process(const float* inL, const float* inR, float* outL, float* outR,
                                int frames)
{
#if defined(__SSE2__)
    const unsigned int control = _mm_getcsr();
    _mm_setcsr(control | 0x8040u);
#endif

    processTyped<float, float>(inL, inR, outL, outR, frames);

#if defined(__SSE2__)
    _mm_setcsr(control);
#endif
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::process64(const double* inL, const double* inR, double* outL,
                                  double* outR, int frames)
{
#if defined(__SSE2__)
    const unsigned int control = _mm_getcsr();
    _mm_setcsr(control | 0x8040u);
#endif

    processTyped<double, double>(inL, inR, outL, outR, frames);

#if defined(__SSE2__)
    _mm_setcsr(control);
#endif
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::updateDerived()
{
    const double fs = (sampleRate_ > 0.0) ? sampleRate_ : 44100.0;
    const double fs2 = fs * 2.0;

    hpActive_ = params_[kHighPass] > 0.0;
    if (hpActive_)
    {
        const double freq = highPassFrequency(params_[kHighPass]);
        setHighPass(hpL_[0], freq, kButterQ1, fs);
        setHighPass(hpL_[1], freq, kButterQ2, fs);
        setHighPass(hpR_[0], freq, kButterQ1, fs);
        setHighPass(hpR_[1], freq, kButterQ2, fs);
    }

    lpActive_ = params_[kLowPass] > 0.0;
    if (lpActive_)
    {
        const double freq = lowPassFrequency(params_[kLowPass]);
        setLowPass(lpL_[0], freq, kButterQ1, fs);
        setLowPass(lpL_[1], freq, kButterQ2, fs);
        setLowPass(lpR_[0], freq, kButterQ1, fs);
        setLowPass(lpR_[1], freq, kButterQ2, fs);
    }

    warmBiasShape_ = softClip(kWarmBias);
    warmMix_ = params_[kWarm] / 100.0;
    warmActive_ = params_[kWarm] > 0.0;
    warmDrive_ = 1.0 + kWarmDriveMax * warmMix_;

    const double referenceRms = kReferenceLevel * 0.707106781186548;
    double warmSum = 0.0;
    double warmEnergy = 0.0;
    for (int i = 0; i < kCurveSteps; ++i)
    {
        const double s = kReferenceLevel * std::sin(2.0 * kPi * i / kCurveSteps);
        const double y = softClip(s * warmDrive_ + kWarmBias) - warmBiasShape_;
        warmSum += y;
        warmEnergy += y * y;
    }
    const double warmMean = warmSum / kCurveSteps;
    double warmVariance = (warmEnergy / kCurveSteps) - warmMean * warmMean;
    if (warmVariance < 0.0)
        warmVariance = 0.0;
    const double warmWetRms = std::sqrt(warmVariance);
    warmComp_ = (warmWetRms > 0.000000001) ? (referenceRms / warmWetRms) : 1.0;

    warmDcR_ = 1.0 - (2.0 * kPi * kDcBlockFreq) / fs2;
    double warmLpFreq = kWarmLpFreq;
    if (warmLpFreq > fs2 * 0.45)
        warmLpFreq = fs2 * 0.45;
    warmLpCoef_ = 1.0 - std::exp(-2.0 * kPi * warmLpFreq / fs2);

    coldMix_ = params_[kCold] / 100.0;
    coldActive_ = params_[kCold] > 0.0;
    coldDrive_ = 1.0 + kColdDriveMax * coldMix_;
    coldHard_ = kColdHardMax * coldMix_;

    double coldSum = 0.0;
    double coldEnergy = 0.0;
    for (int i = 0; i < kCurveSteps; ++i)
    {
        const double s = kReferenceLevel * std::sin(2.0 * kPi * i / kCurveSteps);
        const double y = clipCurve(s * coldDrive_, coldHard_);
        coldSum += y;
        coldEnergy += y * y;
    }
    const double coldMean = coldSum / kCurveSteps;
    double coldVariance = (coldEnergy / kCurveSteps) - coldMean * coldMean;
    if (coldVariance < 0.0)
        coldVariance = 0.0;
    const double coldWetRms = std::sqrt(coldVariance);
    coldComp_ = (coldWetRms > 0.000000001) ? (referenceRms / coldWetRms) : 1.0;

    if (coldActive_)
    {
        setHighShelf(preL_, kHighShelfFreq, kHighShelfGain, kShelfQ, fs2);
        setHighShelf(preR_, kHighShelfFreq, kHighShelfGain, kShelfQ, fs2);
        setHighShelf(deL_, kHighShelfFreq, -kHighShelfGain, kShelfQ, fs2);
        setHighShelf(deR_, kHighShelfFreq, -kHighShelfGain, kShelfQ, fs2);
    }

    outputGainTarget_ = std::pow(10.0, params_[kOutputGain] / 20.0);
    outputGainCoef_ = 1.0 - std::exp(-1.0 / (kGainSmoothTime * fs));
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::designFir()
{
    const int center = kFirTaps / 2;
    double sum = 0.0;

    for (int n = 0; n < kFirTaps; ++n)
    {
        const double t = static_cast<double>(n - center);
        fir_[n] = 0.5 * sinc(0.5 * t) * blackmanHarris(n, kFirTaps);
        sum += fir_[n];
    }

    if (std::fabs(sum) > 0.000000000001)
    {
        for (int n = 0; n < kFirTaps; ++n)
            fir_[n] /= sum;
    }
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::softClip(double x)
{
    if (x >= 3.0)
        return 1.0;
    if (x <= -3.0)
        return -1.0;

    const double x2 = x * x;
    return x * (27.0 + x2) / (27.0 + 9.0 * x2);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::clipCurve(double x, double hard)
{
    const double ax = std::fabs(x);
    const double t = (ax > 1.0) ? 1.0 : ax;
    const double y = t * (2.0 - t);
    const double shaped = (1.0 - hard) * y + hard * t;
    return (x < 0.0) ? -shaped : shaped;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::sinc(double x)
{
    if (std::fabs(x) < 0.000000000001)
        return 1.0;

    const double p = kPi * x;
    return std::sin(p) / p;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::blackmanHarris(int n, int count)
{
    if (count <= 1)
        return 1.0;

    const double x = (2.0 * kPi * n) / static_cast<double>(count - 1);
    return 0.35875 - 0.48829 * std::cos(x) + 0.14128 * std::cos(2.0 * x) -
           0.01168 * std::cos(3.0 * x);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::processBiquad(Biquad& bq, double& sample)
{
    const double out = bq.b0 * sample + bq.z1;
    bq.z1 = bq.b1 * sample - bq.a1 * out + bq.z2;
    bq.z2 = bq.b2 * sample - bq.a2 * out;
    sample = out;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::setHighPass(Biquad& bq, double freq, double q, double fs)
{
    const double w0 = 2.0 * kPi * freq / fs;
    const double cosw = std::cos(w0);
    const double alpha = std::sin(w0) / (2.0 * q);
    const double a0 = 1.0 + alpha;

    bq.b0 = (1.0 + cosw) * 0.5 / a0;
    bq.b1 = -(1.0 + cosw) / a0;
    bq.b2 = (1.0 + cosw) * 0.5 / a0;
    bq.a1 = -2.0 * cosw / a0;
    bq.a2 = (1.0 - alpha) / a0;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::setLowPass(Biquad& bq, double freq, double q, double fs)
{
    const double w0 = 2.0 * kPi * freq / fs;
    const double cosw = std::cos(w0);
    const double alpha = std::sin(w0) / (2.0 * q);
    const double a0 = 1.0 + alpha;

    bq.b0 = (1.0 - cosw) * 0.5 / a0;
    bq.b1 = (1.0 - cosw) / a0;
    bq.b2 = (1.0 - cosw) * 0.5 / a0;
    bq.a1 = -2.0 * cosw / a0;
    bq.a2 = (1.0 - alpha) / a0;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::setHighShelf(Biquad& bq, double freq, double gainDb, double q, double fs)
{
    const double a = std::pow(10.0, gainDb / 40.0);
    const double w0 = 2.0 * kPi * freq / fs;
    const double cosw = std::cos(w0);
    const double alpha = std::sin(w0) / (2.0 * q);
    const double sqrtA = std::sqrt(a);
    const double a0 = (a + 1.0) - (a - 1.0) * cosw + 2.0 * sqrtA * alpha;

    bq.b0 = a * ((a + 1.0) + (a - 1.0) * cosw + 2.0 * sqrtA * alpha) / a0;
    bq.b1 = -2.0 * a * ((a - 1.0) + (a + 1.0) * cosw) / a0;
    bq.b2 = a * ((a + 1.0) + (a - 1.0) * cosw - 2.0 * sqrtA * alpha) / a0;
    bq.a1 = 2.0 * ((a - 1.0) - (a + 1.0) * cosw) / a0;
    bq.a2 = ((a + 1.0) - (a - 1.0) * cosw - 2.0 * sqrtA * alpha) / a0;
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::pushHistory(double* history, const double* in, int frames)
{
    if (frames >= kFirHistory)
    {
        for (int i = 0; i < kFirHistory; ++i)
            history[i] = in[frames - kFirHistory + i];
        return;
    }

    const int keep = kFirHistory - frames;
    for (int i = 0; i < keep; ++i)
        history[i] = history[i + frames];
    for (int i = 0; i < frames; ++i)
        history[keep + i] = in[i];
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::warmSample(double x, int channel)
{
    const double wet = (softClip(x * warmDrive_ + kWarmBias) - warmBiasShape_) * warmComp_;
    const double dc = wet - warmDcX_[channel] + warmDcR_ * warmDcY_[channel];
    warmDcX_[channel] = wet;
    warmDcY_[channel] = dc;
    warmLp_[channel] += warmLpCoef_ * (dc - warmLp_[channel]);
    return x + warmMix_ * (warmLp_[channel] - x);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
double StudioSatTurboDSP::coldSample(double x)
{
    const double wet = clipCurve(x * coldDrive_, coldHard_) * coldComp_;
    return x + coldMix_ * (wet - x);
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
void StudioSatTurboDSP::processWetChunk(const double* inL, const double* inR, int frames)
{
    if (frames <= 0)
        return;
    if (frames > kChunk)
        frames = kChunk;

    for (int i = 0; i < kFirHistory; ++i)
    {
        chunkInL_[i] = upHistoryL_[i];
        chunkInR_[i] = upHistoryR_[i];
    }

    for (int i = 0; i < frames; ++i)
    {
        chunkInL_[kFirHistory + i] = inL[i];
        chunkInR_[kFirHistory + i] = inR[i];
    }

    const int half = kFirTaps / 2;
    for (int i = 0; i < frames; ++i)
    {
        double evenL = 0.0;
        double oddL = 0.0;
        double evenR = 0.0;
        double oddR = 0.0;
        const int base = kFirHistory + i;

        for (int j = 0; j <= half; ++j)
        {
            const double c = fir_[2 * j];
            evenL += c * chunkInL_[base - j];
            evenR += c * chunkInR_[base - j];
        }

        for (int j = 0; j < half; ++j)
        {
            const double c = fir_[2 * j + 1];
            oddL += c * chunkInL_[base - j];
            oddR += c * chunkInR_[base - j];
        }

        upL_[2 * i] = evenL + evenL;
        upL_[2 * i + 1] = oddL + oddL;
        upR_[2 * i] = evenR + evenR;
        upR_[2 * i + 1] = oddR + oddR;
    }

    pushHistory(upHistoryL_, inL, frames);
    pushHistory(upHistoryR_, inR, frames);

    for (int i = 0; i < kFirHistory; ++i)
    {
        chunk2xL_[i] = downHistoryL_[i];
        chunk2xR_[i] = downHistoryR_[i];
    }

    const int total = frames * 2;
    for (int i = 0; i < total; ++i)
    {
        double l = upL_[i];
        double r = upR_[i];

        if (warmActive_)
        {
            l = warmSample(l, 0);
            r = warmSample(r, 1);
        }

        if (coldActive_)
        {
            processBiquad(preL_, l);
            processBiquad(preR_, r);
            l = coldSample(l);
            r = coldSample(r);
            processBiquad(deL_, l);
            processBiquad(deR_, r);
        }

        chunk2xL_[kFirHistory + i] = l;
        chunk2xR_[kFirHistory + i] = r;
    }

    for (int i = 0; i < frames; ++i)
    {
        double l = 0.0;
        double r = 0.0;
        const int base = kFirHistory + 2 * i;

        for (int k = 0; k < kFirTaps; ++k)
        {
            l += fir_[k] * chunk2xL_[base - k];
            r += fir_[k] * chunk2xR_[base - k];
        }

        wetL_[i] = l;
        wetR_[i] = r;
    }

    const int start = total;
    for (int i = 0; i < kFirHistory; ++i)
    {
        downHistoryL_[i] = chunk2xL_[start + i];
        downHistoryR_[i] = chunk2xR_[start + i];
    }

    for (int i = 0; i < frames; ++i)
    {
        outputGain_ += outputGainCoef_ * (outputGainTarget_ - outputGain_);
        wetL_[i] *= outputGain_;
        wetR_[i] *= outputGain_;
    }
}

// Creado por Israel Torres
// El día 27/11/2026 08:56
// alientostd@gmail.com
template <typename TIn, typename TOut>
void StudioSatTurboDSP::processTyped(const TIn* inL, const TIn* inR, TOut* outL, TOut* outR,
                                     int frames)
{
    if (frames <= 0)
        return;

    if (!hpActive_ && !lpActive_ && !warmActive_ && !coldActive_ && outputGain_ == 1.0 &&
        outputGainTarget_ == 1.0)
    {
        for (int i = 0; i < frames; ++i)
        {
            const TIn l = (inL != nullptr) ? inL[i] : static_cast<TIn>(0);
            const TIn r = (inR != nullptr) ? inR[i] : l;
            if (outL != nullptr)
                outL[i] = static_cast<TOut>(l);
            if (outR != nullptr)
                outR[i] = static_cast<TOut>(r);
        }
        return;
    }

    if (!warmActive_ && !coldActive_)
    {
        for (int i = 0; i < frames; ++i)
        {
            double l = (inL != nullptr) ? static_cast<double>(inL[i]) : 0.0;
            double r = (inR != nullptr) ? static_cast<double>(inR[i]) : l;

            if (hpActive_)
            {
                processBiquad(hpL_[0], l);
                processBiquad(hpL_[1], l);
                processBiquad(hpR_[0], r);
                processBiquad(hpR_[1], r);
            }

            if (lpActive_)
            {
                processBiquad(lpL_[0], l);
                processBiquad(lpL_[1], l);
                processBiquad(lpR_[0], r);
                processBiquad(lpR_[1], r);
            }

            outputGain_ += outputGainCoef_ * (outputGainTarget_ - outputGain_);
            const double gain = outputGain_;
            l *= gain;
            r *= gain;

            if (outL != nullptr)
                outL[i] = static_cast<TOut>(l);
            if (outR != nullptr)
                outR[i] = static_cast<TOut>(r);
        }
        return;
    }

    double chunkL[kChunk];
    double chunkR[kChunk];
    int count = 0;
    int offset = 0;

    for (int i = 0; i < frames; ++i)
    {
        double l = (inL != nullptr) ? static_cast<double>(inL[i]) : 0.0;
        double r = (inR != nullptr) ? static_cast<double>(inR[i]) : l;

        if (hpActive_)
        {
            processBiquad(hpL_[0], l);
            processBiquad(hpL_[1], l);
            processBiquad(hpR_[0], r);
            processBiquad(hpR_[1], r);
        }

        if (lpActive_)
        {
            processBiquad(lpL_[0], l);
            processBiquad(lpL_[1], l);
            processBiquad(lpR_[0], r);
            processBiquad(lpR_[1], r);
        }

        chunkL[count] = l;
        chunkR[count] = r;
        ++count;

        if (count == kChunk)
        {
            processWetChunk(chunkL, chunkR, count);

            for (int j = 0; j < count; ++j)
            {
                if (outL != nullptr)
                    outL[offset + j] = static_cast<TOut>(wetL_[j]);
                if (outR != nullptr)
                    outR[offset + j] = static_cast<TOut>(wetR_[j]);
            }

            offset += count;
            count = 0;
        }
    }

    if (count > 0)
    {
        processWetChunk(chunkL, chunkR, count);

        for (int j = 0; j < count; ++j)
        {
            if (outL != nullptr)
                outL[offset + j] = static_cast<TOut>(wetL_[j]);
            if (outR != nullptr)
                outR[offset + j] = static_cast<TOut>(wetR_[j]);
        }
    }
}

} // namespace alientos
