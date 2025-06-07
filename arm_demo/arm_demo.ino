#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// I2C 通信引脚定义
#define I2C_SCL 12
#define I2C_SDA 13

// 舵机脉冲宽度定义
#define SERVOMIN 100  // 舵机最小位置的脉冲长度
#define SERVOMID 306  // 舵机中位位置的脉冲长度
#define SERVOMAX 512  // 舵机最大位置的脉冲长度
#define SERVO_FREQ 50 // 模拟舵机的工作频率 (~50 Hz)

// 创建一个 PWM 驱动对象
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();

// 为每个舵机通道定义一个别名，方便理解
int a1 = 0; // 假设 a1 是基座 (Base)
int a2 = 1; // 假设 a2 是肩部 (Shoulder)
int a3 = 2; // 假设 a3 是肘部 (Elbow)
int a4 = 3; // 假设 a4 是腕部 (Wrist)
int a5 = 4; // 假设 a5 是夹爪 (Gripper)

// 这些变量在您提供的代码中已定义，但未使用。
// 如果您将来需要用到它们，可以保留。
int b2 = 3;
int b3 = 9;
int b4 = 18;
int b5 = 11;

void setup() {
  // 初始化串口通信，用于调试
  Serial.begin(115200);
  // 初始化 I2C 总线
  Wire.begin(I2C_SDA, I2C_SCL);

  // 初始化 PWM 驱动板
  pwm.begin();
  // 设置 PWM 频率为 50Hz
  pwm.setPWMFreq(SERVO_FREQ);

  // --- 设置机械臂的初始姿态 ---
  // 将所有舵机移动到一个安全或起始的位置
  // 在这里，我们将它们移动到 setup() 中定义的初始位置
  pwm.setPWM(a1, 0, SERVOMID);
  pwm.setPWM(a2, 0, SERVOMID);
  pwm.setPWM(a3, 0, SERVOMAX);
  pwm.setPWM(a4, 0, SERVOMIN);
  pwm.setPWM(a5, 0, SERVOMID);
  delay(1000); // 等待1秒，确保舵机到达指定位置
}

void loop() {
  const int steps = 120; // 定义动作的平滑度，步数越多越平滑
  const int speedDelay = 15; // 定义动作的速度，数值越小速度越快

  // --- 第一阶段：从初始位置 (A) 移动到目标位置 (B) ---
  Serial.println("Moving to Position B...");
  for (int i = 0; i <= steps; i++) {
    // 使用 map() 函数为每个需要移动的舵机计算当前步骤的脉冲值
    // a1 保持不动，所以这里没有 a1 的代码
    int pulse2 = map(i, 0, steps, SERVOMID, SERVOMAX);
    int pulse3 = map(i, 0, steps, SERVOMAX, SERVOMID);
    int pulse4 = map(i, 0, steps, SERVOMIN, SERVOMID);
    int pulse5 = map(i, 0, steps, SERVOMID, SERVOMIN-100);
    
    // 将计算出的脉冲值发送给对应的舵机
    pwm.setPWM(a2, 0, pulse2);
    pwm.setPWM(a3, 0, pulse3);
    pwm.setPWM(a4, 0, pulse4);
    pwm.setPWM(a5, 0, pulse5);
    
    delay(speedDelay); // 控制速度
  }
  
  // 在目标位置 (B) 停留2秒
  Serial.println("Arrived at Position B. Waiting...");
  delay(2000);

  // --- 第二阶段：从目标位置 (B) 返回初始位置 (A) ---
  Serial.println("Moving back to Position A...");
  for (int i = 0; i <= steps; i++) {
    // 同样使用 map() 函数，但这次的起止位置相反
    int pulse2 = map(i, 0, steps, SERVOMAX, SERVOMID);
    int pulse3 = map(i, 0, steps, SERVOMID, SERVOMAX);
    int pulse4 = map(i, 0, steps, SERVOMID, SERVOMIN);
    int pulse5 = map(i, 0, steps, SERVOMIN-100, SERVOMID);

    pwm.setPWM(a2, 0, pulse2);
    pwm.setPWM(a3, 0, pulse3);
    pwm.setPWM(a4, 0, pulse4);
    pwm.setPWM(a5, 0, pulse5);
    
    delay(speedDelay);
  }

  // 在初始位置 (A) 停留2秒，然后开始下一次循环
  Serial.println("Arrived at Position A. Waiting...");
  delay(2000);
}