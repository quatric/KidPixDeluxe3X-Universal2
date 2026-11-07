#import "KPPreferences.h"

@implementation KPPreferences

+ (NSArray *)pageNames { return @[@"General", @"Drawing", @"Slide Show", @"Help"]; }

+ (NSArray *)tagsOfPage:(NSInteger)page
{
    switch (page) {
    case 0: return @[@101, @102, @103, @104, @105];
    case 1: return @[@201, @202, @203, @204];
    case 2: return @[@301, @302, @303, @304, @305, @306, @308, @309];
    case 3: return @[@401, @402, @403, @404, @405, @406, @407];
    default: return @[];
    }
}

+ (NSString *)nameForTag:(int)tag
{
    static NSDictionary *names;
    if (!names)
        names = [@{@1: @"Last Preferences Active Page", @101: @"Menu Bar Hiding", @102: @"Default Font Name", @103: @"Default Font Size",
                   @104: @"Skip Startup Movie", @105: @"Loginless", @201: @"Tool Sounds", @202: @"Play Added Music Or Sounds",
                   @203: @"Read Aloud Text Feature", @204: @"Create New Document On Firehose", @301: @"Play Sounds During Slide Show",
                   @302: @"Read Aloud Text During Slide Show", @303: @"Transition Effect", @304: @"Transition Sound Effect",
                   @305: @"Slide Show Interval", @306: @"Background Color", @308: @"Credits Type", @309: @"Author Name",
                   @401: @"Provide Coaching Hints", @402: @"Delay Before Hints", @403: @"Provide Auto Help Hints",
                   @404: @"Provide Auto Help Hints Speaking", @405: @"Delay Before Auto Help Hints Speaking", @406: @"Read Aloud Alerts",
                   @407: @"Default Voice"} retain];
    return names[@(tag)];
}

// The defaults are the shell's: the original's own are not in any file that was read (they sit in the binary's code).
+ (id)defaultForTag:(int)tag
{
    switch (tag) {
    case KPPrefDefaultFontName: return @"Chalkboard";
    case KPPrefDefaultFontSize: return @24;
    case KPPrefToolSounds: case KPPrefPlayAddedSounds: case KPPrefSlideShowSounds: case KPPrefCoachingHints:
    case KPPrefAutoHelpHints: return @YES;
    case KPPrefReadAloud: case KPPrefSlideShowReadAloud: return @YES;      // 3X's Resources/UserDefaults.plist: Read Aloud Text Feature and Read Aloud Text During Slide Show, both 1
    case KPPrefTransition: return @0;                       // Fade: the Slide Show Transition menu's tag for it (KPTransitionFade)
    case KPPrefTransitionSound: return @-1;                 // the transition's own
    case KPPrefSlideInterval: return @3.0;
    case KPPrefCoachingDelay: case KPPrefAutoHelpDelay: return @5.0;
    case KPPrefBackgroundColor: return @[@0.0, @0.0, @0.0];   // red, green and blue, 0 to 1
    case KPPrefAuthorName: case KPPrefDefaultVoice: return @"";
    case KPPrefLastPage: case KPPrefCreditsType: return @0;
    default: return @NO;
    }
}

+ (NSString *)keyForTag:(int)tag { return [NSString stringWithFormat:@"KPPref%d", tag]; }

+ (id)valueForTag:(int)tag
{
    id stored = [[NSUserDefaults standardUserDefaults] objectForKey:[self keyForTag:tag]];
    return stored ?: [self defaultForTag:tag];
}

+ (void)setValue:(id)value forTag:(int)tag
{
    if (![self nameForTag:tag]) return;
    NSString *key = [self keyForTag:tag];
    if (value) [[NSUserDefaults standardUserDefaults] setObject:value forKey:key];
    else [[NSUserDefaults standardUserDefaults] removeObjectForKey:key];
}

+ (BOOL)boolForTag:(int)tag { return [[self valueForTag:tag] boolValue]; }
+ (double)doubleForTag:(int)tag { return [[self valueForTag:tag] doubleValue]; }
+ (NSInteger)integerForTag:(int)tag { return [[self valueForTag:tag] integerValue]; }
+ (NSString *)stringForTag:(int)tag { id value = [self valueForTag:tag]; return [value isKindOfClass:[NSString class]] ? value : @""; }

+ (void)resetAll
{
    for (NSInteger page = 0; page < (NSInteger)[[self pageNames] count]; page++)
        for (NSNumber *tag in [self tagsOfPage:page]) [self setValue:nil forTag:[tag intValue]];
    [self setValue:nil forTag:KPPrefLastPage];
}

@end
