L = open('src/shared/game/roomsets.c').read().split('\n')
out = [l for i, l in enumerate(L) if i not in (506, 540)]
open('src/shared/game/zz_scratch.c', 'w').write('\n'.join(out))
