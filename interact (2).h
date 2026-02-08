#include <AccelStepper.h>

#define X_STEP_PIN  47
#define X_DIR_PIN   48
#define Y_STEP_PIN  11
#define Y_DIR_PIN   10
#define stepInMM 160

AccelStepper stepperX(AccelStepper::DRIVER, X_STEP_PIN, X_DIR_PIN);
AccelStepper stepperY(AccelStepper::DRIVER, Y_STEP_PIN, Y_DIR_PIN);

void step_init() 
{
  const long MAX_SPEED = 2000;     // шагов/сек
  const long ACCELERATION = 500;   // шагов/сек²


  stepperX.setMaxSpeed(MAX_SPEED);
  stepperX.setAcceleration(ACCELERATION);
  stepperY.setMaxSpeed(MAX_SPEED);
  stepperY.setAcceleration(ACCELERATION);

}


long mmToSteps(float mm, int stepsPerMM) {
  return (long)(mm * stepsPerMM); // настроить
} 

void useHand(int com, int x_pos, int y_pos, int z_pos) {
  if (com == 0) {
    long targetX = mmToSteps(x_pos, stepInMM);
    long targetY = mmToSteps(y_pos, stepInMM);



    stepperX.moveTo(targetX);
    stepperY.moveTo(targetY);


  }
  else if (com == 255) {
    stepperX.moveTo(0);
    stepperY.moveTo(0);
    Serial.println("Homing...");
  }
}

void  step_run()
{
  stepperX.run();
  stepperY.run();
}