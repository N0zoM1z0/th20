void YELLOW_FIRST_OWNER::update_options(int count) {
    for (int index = 0; index < count; ++index) {
        const FVector position = player(0)->option(index)->previous_position_ref();
        if (YELLOW_FIRST_ANIMATIONS[index] == 0) {
            EffectParameters parameters;
            parameters.position = player(0)->position_ref();
            YELLOW_FIRST_ANIMATIONS[index].value =
                particle_effect_info_for_session(0)->spawn_effect(7, parameters, nullptr).value;
            YELLOW_FIRST_ANIMATIONS[index].set_scale(32.0f, 1.0f);
            YELLOW_FIRST_DAMAGE[index].retire();
            YELLOW_FIRST_DAMAGE[index].value =
                hit_controller(0)->create_circle(position, 32.0f, 0.0f, 9999999, 2).value;
            YELLOW_FIRST_DAMAGE[index].resolve()->set_hit_interval(3);
            YELLOW_FIRST_DAMAGE[index].resolve()->set_damage_limit(9999999);
            YELLOW_FIRST_DAMAGE[index].resolve()->set_marks_enemy(1);
        }
        YELLOW_FIRST_ANIMATIONS[index].set_position_forward(position);
        YELLOW_FIRST_DAMAGE[index].set_position(position);
    }
    for (int index = count; index < 4; ++index) {
        YELLOW_FIRST_ANIMATIONS[index].retire();
        YELLOW_FIRST_DAMAGE[index].retire();
    }
}
