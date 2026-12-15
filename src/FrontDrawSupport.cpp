#include "TextLine.hpp"
#include "Card.hpp"
#include "Session.hpp"
#include "Player.hpp"
#include "LockRegistry.hpp"
#include <algorithm>
#include <charconv>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <mutex>

namespace th20 {

extern const std::int32_t native_item_progress_thresholds_standard[31];
std::int32_t format_padded_integer(char* buffer,std::int32_t value,
                                    std::int32_t width,char pad) {
    auto result=std::to_chars(&buffer[0],&buffer[255],value,10);
    std::int32_t length=static_cast<std::int32_t>(result.ptr-buffer);
    std::int32_t padding=width-length;
    if (padding>0) {
        for (std::int32_t i=0;i<length;++i)
            buffer[length-1+padding-i]=buffer[length-1-i];
        for (std::int32_t i=0;i<padding;++i) buffer[i]=pad;
        buffer[length+padding]='\0';
    } else buffer[length]='\0';
    return length+padding;
}
void format_grouped_score(char* buffer,std::int32_t capacity,std::int64_t value);

void AsciiInf::set_scale(float x,float y) { scale_x=x;scale_y=y; }
void AsciiInf::set_shadow_color(std::uint32_t value) { shadow_color=value; }
void AsciiInf::set_shadow_alpha(std::uint8_t value) { shadow_channels.alpha=value; }
void AsciiInf::set_shadow(std::uint32_t value) { shadow=value; }
void AsciiInf::set_field_1a1e4(std::int32_t value) { field_1a1e4=value; }
void AsciiInf::set_field_1a1c8(std::uint32_t value) { field_1a1c8=value; }
void AsciiInf::set_field_1a1d8(std::uint32_t value) { field_1a1d8=value; }
void AsciiInf::set_font_width(std::int32_t value) { font_width=value; }
void AsciiInf::set_frames(std::int32_t value) { frames=value; }
void AsciiInf::set_blend(std::uint32_t value) { blend=value; }
void AsciiInf::set_rotation(float value) { rotation=value; }
void AsciiInf::reset_style() {
    set_color(0xFFFFFFFF);
    set_field_1a1c8(0xFFFFFFFF);
    set_shadow_color(0xFF000000);
    set_field_1a1d8(0);
    set_font_width(9);
    set_scale(1.0f, 1.0f);
    set_shadow(0);
    set_font(0);
    set_field_1a1e4(2);
    set_layer(0);
    set_frames(0);
    set_alignment(1, 1);
    set_rotation(0.0f);
    set_blend(0);
}

char* AsciiInf::next_text_buffer() {
    return line_count>=320 ? text_buffer : lines[line_count].text;
}
void __cdecl AsciiInf::render_format(const FVector& position,const char* format,...) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    char* buffer=next_text_buffer();
    va_list arguments;
    va_start(arguments,format);
    vsprintf_s(buffer,256,format,arguments);
    enqueue_text(position);
    va_end(arguments);
}
void AsciiInf::render_number(const FVector& position,std::int32_t value) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    char* buffer=next_text_buffer();
    auto result=std::to_chars(&buffer[0],&buffer[255],value,10);
    *result.ptr='\0';
    enqueue_text(position);
}
void AsciiInf::render_number(const FVector& position,std::int32_t value,
                            std::int32_t width,char pad) {
    char* buffer=next_text_buffer();
    format_padded_integer(buffer,value,width,pad);
    enqueue_text(position);
}
void AsciiInf::render_number(const FVector& position,std::int32_t value,
                            std::string_view suffix) {
    char* buffer=next_text_buffer();
    auto result=std::to_chars(&buffer[0],&buffer[255],value,10);
    suffix.copy(result.ptr,suffix.size());
    result.ptr[suffix.size()]='\0';
    enqueue_text(position);
}
void AsciiInf::render_number(const FVector& position,std::string_view prefix,
                            std::int32_t value) {
    char* buffer=next_text_buffer();
    prefix.copy(buffer,prefix.size());
    auto result=std::to_chars(&buffer[prefix.size()],&buffer[255],value,10);
    result.ptr[0]='\0';
    enqueue_text(position);
}
void AsciiInf::render_number(const FVector& position,std::string_view prefix,
                            std::int32_t value,std::string_view suffix) {
    char* buffer=next_text_buffer();
    prefix.copy(buffer,prefix.size());
    auto result=std::to_chars(&buffer[prefix.size()],&buffer[255],value,10);
    suffix.copy(result.ptr,suffix.size());
    result.ptr[suffix.size()]='\0';
    enqueue_text(position);
}
void AsciiInf::render_text(const FVector& position,std::string_view text) {
    if (line_count>=320) return;
    char* buffer=lines[line_count].text;
    strcpy_s(buffer,256,text.data());
    enqueue_text(position);
}
void AsciiInf::render_score(const FVector& position,std::int64_t score,
                           std::int32_t continues) {
    char* buffer=next_text_buffer();
    format_grouped_score(buffer,256,score*10+continues);
    render_text(position,buffer);
}

std::int32_t Session::field_68_value() { return field_68; }
std::int32_t CardInf::last_frames_value() { return static_cast<std::int32_t>(last_frames); }
void CardInf::decode_time(std::int32_t* seconds,std::int32_t* hundredths) {
    if (invalid_encoded_time()) {
        *seconds=999;
        *hundredths=99;
    } else {
        *seconds=(encoded_time/100%1000+934)%1000;
        *hundredths=(encoded_time%100+67)%100;
    }
}
std::int32_t PlayerRecord::clamped_field_c4() {
    field_c4=std::clamp(field_c4,0,100);
    return field_c4;
}
std::uint32_t current_progress_threshold() {
    return native_item_progress_thresholds_standard[player_record(0)->clamped_field_c4()];
}

std::int32_t PlayerFeedback::combo_active() {
    Timer& timer=*this;
    return timer.greater_than(0);
}
void PlayerFeedback::draw() {
    if (static_cast<std::int32_t>(field_30)>=1 &&
        static_cast<std::int32_t>(field_34)<static_cast<std::int32_t>(field_30)) {
        if (combo_active()) {
            field_34=field_30;
            timer_10=120;
        }
    }
    if (field_34!=0) {
        FVector position(56.0f,72.0f,0.0f);
        current_ascii->set_color(0xffffff00);
        if (!combo_active()) {
            if (timer_10%6<3) current_ascii->set_color(0xffffff00);
            else current_ascii->set_color(0x80808080);
        }
        current_ascii->set_alpha(enabled?64:255);
        current_ascii->set_shadow_alpha(enabled?64:255);
        current_ascii->set_font(6);
        current_ascii->set_layer(0);
        current_ascii->set_scale(1.0f,1.0f);
        current_ascii->set_alignment(2,2);
        current_ascii->render_number(position,field_34);
        current_ascii->set_alignment(1,2);
        current_ascii->set_scale(0.8f,0.8f);
        if (static_cast<std::int32_t>(field_34)>1) current_ascii->render_text(position,"hits");
        else current_ascii->render_text(position,"hit");
        current_ascii->set_scale(1.0f,1.0f);
        current_ascii->set_color(0xffffffff);
        current_ascii->set_alpha(255);
        current_ascii->set_shadow_alpha(255);
        current_ascii->set_layer(0);
        current_ascii->set_alignment(1,1);
        current_ascii->set_font(0);
    }
}

}
