
#include "control/PID.hpp"

// 値を指定範囲に制限
static inline float clampf(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}

// 制御周期の設定 [ms]
void PID::set_calc_period_ms(float period_ms) {
    if (period_ms <= 0.0f) return;

    dt = period_ms * 0.001f;
}

// 制御周期の設定 [us]
void PID::set_calc_period_us(float period_us) {
    if (period_us <= 0.0f) return;

    dt = period_us * 0.000001f;
}

// PIDゲインの設定
void PID::set_gain(float kp, float ki, float kd) {
    this->kp = kp;
    this->ki = ki;
    this->kd = kd;
}

// 積分範囲の設定
void PID::set_integral_limit(float min, float max) {
    if (min > max) {
        float temp = min;
        min = max;
        max = temp;
    }

    integral_min = min;
    integral_max = max;

    // 既存の積分値も新しい範囲に制限
    integral = clampf(integral, integral_min, integral_max);
}

// 出力範囲の設定
void PID::set_output_limit(float min, float max) {
    if (min > max) {
        float temp = min;
        min = max;
        max = temp;
    }

    output_min = min;
    output_max = max;
}

// 偏差の計算
float PID::calculate_error(float target, float now) {
    return target - now;
}

// 積分値の更新
float PID::calculate_integral(float error) {
    integral += error * dt;

    integral = clampf(
        integral,
        integral_min,
        integral_max
    );

    return integral;
}

// 微分値の計算
float PID::calculate_derivative(float error) {
    // 初回計算時は微分値を0とする
    if (!has_prev_error) {
        prev_error = error;
        has_prev_error = true;
        return 0.0f;
    }

    float derivative = (error - prev_error) / dt;
    prev_error = error;

    return derivative;
}


float PID::calculate(float target, float now, float ff) {
    float error = calculate_error(target, now);

    float derivative = calculate_derivative(error);

    // 積分更新前の出力
    float output_without_integral =
          kp * error
        + ki * integral
        + kd * derivative
        + ff;

    // 積分を許可するか判定
    bool allow_integral = true;

    float integral_direction = ki * error;

    if (output_without_integral >= output_max && integral_direction > 0.0f) {
        allow_integral = false;
    }

    if (output_without_integral <= output_min && integral_direction < 0.0f) {
        allow_integral = false;
    }

    // 積分更新
    if (allow_integral) calculate_integral(error);

    // PID + FF
    float output =
          kp * error
        + ki * integral
        + kd * derivative
        + ff;

    return clampf(output, output_min, output_max);
}

// 計算状態のリセット
void PID::reset() {
    integral = 0.0f;
    prev_error = 0.0f;
    has_prev_error = false;
}