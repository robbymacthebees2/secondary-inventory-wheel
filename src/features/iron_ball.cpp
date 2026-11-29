void update_ball_and_chain_swing_speed() {
    auto* player = daAlink_getAlinkActorClass();
    if (player == nullptr || !player->checkIronBallEquip() ||
        !player->checkIronBallSwingAnime() || player->mpHIO == nullptr)
    {
        return;
    }

    f32 speed = player->mpHIO->mItem.mIronBall.m.mTurnAnmSpeed;
    if (get_bool_option(g_doubleBallAndChainSwingSpeed, false)) {
        speed *= 2.0f;
    }
    player->mUnderFrameCtrl[0].setRate(speed);
    player->mUpperFrameCtrl[2].setRate(speed);
}
