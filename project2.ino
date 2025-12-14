// تعريف البنانات (Pins)
const int TRIG_PIN = 6;
const int ECHO_PIN = 7;
const int Buzzer_PIN = 11;

// تعريف بنانات الـ LEDs الجديدة
const int LED_RED_PIN = 3;       // خطر (أقل من 5 سم)
const int LED_YELLOW_PIN = 4;    // تحذير (5-15 سم)
const int LED_GREEN_PIN = 5;     // آمن (أكبر من 15 سم)

// عتبات المسافة
const int DANGER_THRESHOLD = 5;  // أحمر
const int WARNING_THRESHOLD = 15; // أصفر
const int MAX_ALERT_DISTANCE = 30; // أقصى مسافة لقياس تردد البازر

float duration_us, distance_cm;

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(Buzzer_PIN, OUTPUT);
  
  // تعريف بنانات LEDs كمخرجات
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_YELLOW_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);

  // إطفاء جميع الـ LEDs في البداية
  digitalWrite(LED_RED_PIN, LOW);
  digitalWrite(LED_YELLOW_PIN, LOW);
  digitalWrite(LED_GREEN_PIN, LOW);
}

void loop() {

  // 1. قياس المسافة (نفس الكود الأصلي)
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration_us = pulseIn(ECHO_PIN, HIGH);
  distance_cm = duration_us * 0.0343 / 2;

  // 2. منطق التحذير المتعدد الألوان والبازر المتناسب

  // إطفاء جميع الـ LEDs والـ Buzzer قبل بدء التقييم
  digitalWrite(LED_RED_PIN, LOW);
  digitalWrite(LED_YELLOW_PIN, LOW);
  digitalWrite(LED_GREEN_PIN, LOW);
  noTone(Buzzer_PIN); 

  if (distance_cm < DANGER_THRESHOLD) {
    // المستوى 1: خطر أحمر
    digitalWrite(LED_RED_PIN, HIGH);
    
    // تردد عالي ثابت للخطر الشديد
    tone(Buzzer_PIN, 4000); 

  } else if (distance_cm < WARNING_THRESHOLD) {
    // المستوى 2: تحذير أصفر
    digitalWrite(LED_YELLOW_PIN, HIGH);

    // حساب تردد البازر المتناسب (بين 5 سم و 15 سم)
    // التردد: كلما اقتربت المسافة (5 سم)، زاد التردد (2500 هرتز)
    //         كلما ابتعدت المسافة (15 سم)، قل التردد (1000 هرتز)
    int freq = map(distance_cm, DANGER_THRESHOLD, WARNING_THRESHOLD, 2500, 1000);
    tone(Buzzer_PIN, freq);
    
  } else if (distance_cm < MAX_ALERT_DISTANCE) {
    // المستوى 3: مسافة آمنة نسبياً (أخضر)، مع إمكانية إرسال تردد خافت أو إيقاف التنبيه
    digitalWrite(LED_GREEN_PIN, HIGH);
    
    // تردد منخفض جداً أو لا يوجد صوت
    tone(Buzzer_PIN, 500); // صوت منخفض جداً كإشارة لتشغيل النظام
    delay(50);
    noTone(Buzzer_PIN);
    
  } else {
    // المستوى 4: مسافة بعيدة جداً (إطفاء كل شيء)
    digitalWrite(LED_GREEN_PIN, HIGH); // يمكن الإبقاء على الأخضر دليلاً على حالة التشغيل
    noTone(Buzzer_PIN);
  }

  // 3. طباعة المسافة
  Serial.print("Distance: ");
  Serial.print(distance_cm);
  Serial.println(" cm");

  delay(200); // تقليل التأخير لزيادة سرعة استجابة البازر
}