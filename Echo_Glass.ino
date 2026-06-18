/* =========================================================================
 * _ 
 * _[_]_      ______      _             _____ _                 
 * | |      |  ____|    | |           / ____| |                
 * | |      | |__   ___ | |__   ___  | |  __| | __ _ ___ ___   
 * | |      |  __| / __|| '_ \ / _ \ | | |_ | |/ _` / __/ __|  
 * _|_|_     | |___| (__ | | | | (_) || |__| | | (_| \__ \__ \  
 * |:::::|    |______\___||_| |_|\___/  \_____|_|\__,_|___/___/  
 * |:::::|                                                     
 * |:::::|            ~ The Mindful Tracker ~
 * |_____|    
 * * Target Hardware : M5Stick S3
 * Project Purpose : A personal harm-reduction tool designed to track 
 * intake and encourage self-reflection.
 * * Developed by    : M5RogueOps
 * - - Website         : https://www.ethicalhackersden.org/
 * * Features:
 * - Persistent Session & Lifetime Tracking
 * - Emptying Glass Animation with Froth
 * - Randomized Supportive Messaging
 * - Audio Reflection ("Sobering Truth") Loop
 * ========================================================================= */
#include <M5Unified.h>
#include <Preferences.h>

Preferences preferences;

// Statistics
int totalBeers = 0;
int sessionBeers = 0;

// Audio Recording Configuration
static constexpr size_t RECORD_TIME = 5; // 5 seconds of audio
static constexpr uint32_t SAMPLE_RATE = 16000;
static constexpr size_t BUFFER_SIZE = SAMPLE_RATE * 2 * RECORD_TIME; 
uint8_t* rec_data = nullptr;
bool has_recording = false;

// ==========================================
// --- EASILY ADD OR CHANGE MESSAGES HERE ---
// ==========================================
// Max ~10 characters per line so it doesn't run off the narrow screen.
struct Message {
    String line1;
    String line2;
    String line3;
};

Message messages[] = {
    // 1-10: Self-Love & Worth
    {"You are", "worthy of", "healing."},
    {"Love", "yourself", "today."},
    {"You matter", "so very", "much."},
    {"Be kind", "to your", "mind."},
    {"Give", "yourself", "grace."},
    {"You", "deserve", "peace."},
    {"Your life", "is a", "gift."},
    {"You are", "enough", "as is."},
    {"Choose", "you", "tonight."},
    {"Stay safe,", "stay", "strong."},

    // 11-20: Pausing & Stopping
    {"Put the", "glass", "down."},
    {"Take a", "deep", "breath."},
    {"Let it", "go for", "now."},
    {"Pause", "for a", "moment."},
    {"Rest your", "body", "now."},
    {"You can", "stop", "here."},
    {"Call it", "a night,", "friend."},
    {"Walk", "away", "now."},
    {"No more", "is", "needed."},
    {"Time for", "some", "water."},

    // 21-30: Thinking of Tomorrow
    {"Think of", "tomorrow", "morning."},
    {"Wake up", "feeling", "fresh."},
    {"Protect", "your", "future."},
    {"Future you", "says", "thanks."},
    {"Tomorrow", "needs", "you."},
    {"Save some", "joy for", "later."},
    {"Rest now,", "shine", "later."},
    {"A clear", "head is", "waiting."},
    {"Better", "days are", "ahead."},
    {"Sleep", "soundly", "tonight."},

    // 31-40: Reassurance & Support
    {"I am", "proud of", "you."},
    {"You are", "not", "alone."},
    {"We care", "about", "you."},
    {"It is ok", "to just", "stop."},
    {"You are", "doing", "great."},
    {"Small", "steps", "matter."},
    {"This is", "hard but", "worth it."},
    {"I believe", "in", "you."},
    {"You have", "got", "this."},
    {"Every step", "counts", "now."},

    // 41-50: Inner Strength & Control
    {"Choose", "health", "tonight."},
    {"Be your", "own best", "friend."},
    {"Sip on", "water", "instead."},
    {"You are", "so deeply", "loved."},
    {"Give it", "a rest,", "friend."},
    {"Find your", "peace", "within."},
    {"Quiet", "the mind,", "rest."},
    {"You are", "in", "control."},
    {"Honor", "your", "limits."},
    {"Trust", "the", "process."},

    // 51-60: Positivity & Moving Forward
    {"Hold on", "to your", "hope."},
    {"You are", "a bright", "light."},
    {"Keep", "moving", "forward."},
    {"You have", "so much", "value."},
    {"Leave the", "glass", "empty."},
    {"Fill up", "on love,", "not this."},
    {"You are", "safe", "here."},
    {"Take care", "of", "yourself."},
    {"You can", "say no", "now."},
    {"End the", "night", "well."},

    // 61-70: Physical & Mental Check-ins
    {"Your mind", "needs", "rest."},
    {"Stay", "present", "now."},
    {"Feel your", "feelings,", "breathe."},
    {"You are", "brave", "to stop."},
    {"Let your", "body", "heal."},
    {"Find joy", "in the", "quiet."},
    {"You are", "worth the", "effort."},
    {"Break the", "cycle", "tonight."},
    {"You have", "the", "power."},
    {"Drink a", "glass of", "water."},

    // 71-80: Winding Down
    {"Wash your", "face,", "rest."},
    {"You will", "thank", "yourself."},
    {"Choose", "clarity", "now."},
    {"Protect", "your", "peace."},
    {"It is time", "to wind", "down."},
    {"You are", "a good", "person."},
    {"Don't let", "it win", "tonight."},
    {"Step back", "and", "breathe."},
    {"Show", "yourself", "love."},
    {"You are", "doing", "your best."},

    // 81-90: Comfort & Encouragement
    {"Keep your", "head up", "high."},
    {"You are", "seen and", "loved."},
    {"Let the", "night", "end."},
    {"Embrace", "the", "calm."},
    {"No more", "drinks", "needed."},
    {"You are", "stronger", "than it."},
    {"Love your", "body", "well."},
    {"Treat", "yourself", "kindly."},
    {"You have", "done", "enough."},
    {"Close", "your", "eyes."},

    // 91-100: Final Gentle Reminders
    {"Give your", "liver a", "break."},
    {"You are", "important", "to us."},
    {"Keep", "your joy", "intact."},
    {"Stop", "while", "ahead."},
    {"You are", "capable", "of this."},
    {"Let love", "fill your", "cup."},
    {"You are", "healing", "now."},
    {"It stops", "with you", "today."},
    {"Find your", "balance", "friend."},
    {"I am glad", "you are", "here."}
};

const int numMessages = sizeof(messages) / sizeof(messages[0]); 
// ==========================================

// Function to draw the beer with a frothy head on the IPS LCD
void drawBeer(int fillPercent) {
    int screenW = M5.Display.width();
    int screenH = M5.Display.height();
    
    // Glass dimensions adjusted for Portrait
    int glassW = 80;
    int glassH = 120;
    int glassX = (screenW - glassW) / 2;
    int glassY = (screenH - glassH) / 2 + 20; 

    // Draw glass outline
    M5.Display.drawRect(glassX - 2, glassY - 2, glassW + 4, glassH + 4, TFT_LIGHTGRAY);
    
    // Calculate total liquid fill
    int fillHeight = (fillPercent * glassH) / 100;
    int emptyHeight = glassH - fillHeight;
    
    // Draw empty space (black)
    M5.Display.fillRect(glassX, glassY, glassW, emptyHeight, TFT_BLACK); 
    
    // Draw the beer and the head
    if (fillHeight > 0) {
        int headHeight = 15; // Set the froth to be 15 pixels tall
        if (headHeight > fillHeight) {
            headHeight = fillHeight; // Shrink the head if the glass is almost empty
        }
        int liquidHeight = fillHeight - headHeight;
        
        // Draw the white head
        M5.Display.fillRect(glassX, glassY + emptyHeight, glassW, headHeight, TFT_WHITE);
        
        // Draw the orange liquid beneath the head
        if (liquidHeight > 0) {
            M5.Display.fillRect(glassX, glassY + emptyHeight + headHeight, glassW, liquidHeight, TFT_ORANGE);
        }
    }
}

// Function to draw the main interface
void drawMainScreen() {
    M5.Display.fillScreen(TFT_BLACK);
    drawBeer(100); 
    
    M5.Display.setCursor(5, 5);
    M5.Display.setTextSize(2);
    M5.Display.setTextColor(TFT_WHITE, TFT_BLACK);
    M5.Display.printf("Session:%d", sessionBeers);
    M5.Display.setCursor(5, 25);
    M5.Display.printf("Total:%d", totalBeers);
    
    M5.Display.setTextSize(1);
    M5.Display.setCursor(5, M5.Display.height() - 15);
    M5.Display.println("A:Drink | B:Rec/Play");
}

void setup() {
    auto cfg = M5.config();
    cfg.internal_mic = true;
    cfg.internal_spk = true;
    M5.begin(cfg);

    // Initialize Preferences
    preferences.begin("beer_tracker", false);
    totalBeers = preferences.getInt("total", 0);

    // Allocate memory for the audio recording in PSRAM
    rec_data = (uint8_t*)heap_caps_malloc(BUFFER_SIZE, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (rec_data == nullptr) {
        rec_data = (uint8_t*)malloc(BUFFER_SIZE);
    }

    // Set rotation "longways" (0 = Portrait)
    M5.Display.setRotation(0); 
    drawMainScreen();
}

void loop() {
    M5.update();

    // BtnA (Main Button) - Log a Drink
    if (M5.BtnA.wasPressed()) {
        sessionBeers++;
        totalBeers++;
        preferences.putInt("total", totalBeers);

        // Animation: empty the glass
        for(int i = 100; i >= 0; i -= 10) {
            drawBeer(i);
            M5.Speaker.setVolume(100); 
            M5.Speaker.tone(1500 + (i * 10), 50); 
            delay(100);
        }

        // --- RANDOMIZED MESSAGING PHASE ---
        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.setTextDatum(middle_center);
        M5.Display.setTextSize(2);
        M5.Display.setTextColor(TFT_CYAN, TFT_BLACK);
        
        int centerX = M5.Display.width() / 2;
        
        int randIndex = random(numMessages); 
        
        M5.Display.drawString(messages[randIndex].line1, centerX, 80);
        M5.Display.drawString(messages[randIndex].line2, centerX, 120);
        M5.Display.drawString(messages[randIndex].line3, centerX, 160);
        
        delay(4000); 
        
        M5.Display.setTextDatum(top_left); 
        drawMainScreen(); 
    }

    // BtnB (Side Button) - Record / Playback Audio
    if (M5.BtnB.wasPressed()) {
        if (!has_recording) {
            M5.Display.fillScreen(TFT_RED);
            M5.Display.setTextDatum(middle_center);
            M5.Display.setTextColor(TFT_WHITE, TFT_RED);
            M5.Display.drawString("RECORDING", M5.Display.width()/2, M5.Display.height()/2 - 15);
            M5.Display.setTextSize(1);
            M5.Display.drawString("Speak now...", M5.Display.width()/2, M5.Display.height()/2 + 10);
            
            M5.Speaker.end();
            delay(50); 
            
            M5.Mic.begin();
            M5.Mic.record(rec_data, BUFFER_SIZE, SAMPLE_RATE);
            while(M5.Mic.isRecording()) {
                delay(10); 
            }
            M5.Mic.end();
            has_recording = true; 
            
            M5.Display.setTextDatum(top_left);
            drawMainScreen();
            M5.Speaker.begin();
            
        } else {
            M5.Display.fillScreen(TFT_BLUE);
            M5.Display.setTextDatum(middle_center);
            M5.Display.setTextSize(2);
            M5.Display.setTextColor(TFT_WHITE, TFT_BLUE);
            M5.Display.drawString("PLAYING", M5.Display.width()/2, M5.Display.height()/2 - 15);
            M5.Display.drawString("BACK", M5.Display.width()/2, M5.Display.height()/2 + 10);
            
            M5.Mic.end();
            delay(50);
            M5.Speaker.begin();
            M5.Speaker.setVolume(255);
            
            M5.Speaker.playRaw(rec_data, BUFFER_SIZE, SAMPLE_RATE, false, 1, 0);
            while(M5.Speaker.isPlaying()) {
                delay(10); 
            }
            
            has_recording = false; 
            
            M5.Display.setTextDatum(top_left);
            drawMainScreen();
        }
    }
}
