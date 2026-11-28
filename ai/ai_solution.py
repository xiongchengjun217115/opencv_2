from pathlib import Path
import argparse
import cv2


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('input', nargs='?', default='docs/homework.png')
    parser.add_argument('output', nargs='?', default='ai_result.png')
    args = parser.parse_args()
    im = cv2.imread(args.input)
    if im is None:
        raise SystemExit(f'Cannot read {args.input}')
    h = cv2.cvtColor(im, cv2.COLOR_BGR2HSV)
    m = cv2.inRange(h, (95, 90, 75), (115, 255, 255))
    cs = cv2.findContours(m, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)[0]
    o = im.copy()
    n = 0
    for c in cs:
        x, y, w, hh = cv2.boundingRect(c)
        a = cv2.contourArea(c)
        if (7 <= a <= 100 and 4 <= w <= 15 and 3 <= hh <= 9
                and 1 <= w/hh < 2.4 and a/(w*hh) >= .5
                and cv2.mean(h[y:y+hh, x:x+w], mask=m[y:y+hh, x:x+w])[2] >= 100):
            cv2.rectangle(o, (x-30, y-8), (x+w+4, y+29), (0, 255, 0), 2)
            n += 1
    print(n)
    if not cv2.imwrite(args.output, o):
        raise SystemExit(f'Cannot save {args.output}')


if __name__ == '__main__':
    main()
