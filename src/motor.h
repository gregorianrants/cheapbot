typedef struct{
char EN;
char MC1;
char MC2;
}Motor;

void forward (Motor *motor, int rate);
void reverse (Motor *motor, int rate);
void brake (Motor *motor);
void setupMotor(Motor *motor);
