#pragma once
namespace ghl {
struct NativeCall { unsigned int address,word; };
struct NativeProfile {
    unsigned int version,caps,state,stub,wrapperBranch,capsSlot,stateSlot;
    NativeCall calls[4];
};
inline bool menuCapsCaller(const NativeProfile* p,unsigned int lr) { return p && lr==p->calls[0].address+4; }
inline bool menuStateCaller(const NativeProfile* p,unsigned int lr) { return p && lr==p->calls[1].address+4; }
inline const NativeProfile* nativeProfile(unsigned int title,unsigned int media,unsigned int version,unsigned int base) {
    // TU7 addresses were captured from this user's running retail console,
    // then matched to the XAM imports and both native input consumers.
    static const NativeProfile profiles[]={
        {6,0x82b4b308,0x82b4b310,0x82c37600,0x480eba6c,0x820005c8,0x820004c8,
         {{0x82a6cf84,0x480de385},{0x82a6cf94,0x480de37d},{0x82a6d7dc,0x480ddb2d},{0x82a6d7ec,0x480ddb25}}},
        {0x706,0x82c62480,0x82c62488,0x82d6e680,0x4810b9ec,0x820005e4,0x820004cc,
         {{0x82b79dcc,0x480e86b5},{0x82b79ddc,0x480e86ad},{0x82b7a624,0x480e7e5d},{0x82b7a634,0x480e7e55}}}
    };
    if(title!=0x41560920 || media!=0x7b22125d || base!=6)return 0;
    for(unsigned int i=0;i<2;++i)if(profiles[i].version==version)return &profiles[i];
    return 0;
}
}
