use std::fs::read_to_string;

fn read_lines(filename: &str) -> Vec<String> {
    let mut result = Vec::new();
    for line in read_to_string(filename).unwrap().lines() {
        result.push(line.to_string())
    }
    result
}

fn digit_count(mut n: i64) -> u32 {
    let mut count = 0;
    while n > 0 {
        count += 1;
        n /= 10;
    }
    count
}

fn main() {
    let line = &read_lines("./input.txt")[0];
    let str_ranges = line.split(",");
    let mut ranges: Vec<(i64, i64)> = Vec::new();
    for range in str_ranges {
        let parts: Vec<&str> = range.split("-").collect();
        ranges.push((parts[0].parse::<i64>().unwrap(), parts[1].parse::<i64>().unwrap()));
    }

    let mut bads: Vec<i64> = Vec::new(); // 0-based
    let n_max = 1000000;
    for i in 1..=n_max {
        bads.push(10_i64.pow(digit_count(i))*i + i);
    }

    let mut pref_sum: Vec<i64> = vec![0; bads.len()+1]; // 1-based
    for i in 1..bads.len() {
        pref_sum[i as usize] = pref_sum[(i-1) as usize]+bads[(i-1) as usize];
    }

    let mut total_sum: i64 = 0;

    for (l, r) in ranges {
        let res_left  = bads.binary_search_by(|x| x.cmp(&l));
        let res_right = bads.binary_search_by(|x| x.cmp(&r));
        let mut i;
        let mut j;
        if res_left.is_ok() {
            i = res_left.ok().unwrap();
        }
        else {
            i = res_left.err().unwrap();
        }
        if res_right.is_ok() {
            j = res_right.ok().unwrap();
        }
        else {
            j = res_right.err().unwrap()-1;
        }
        i += 1;
        j += 1;
        if j >= i {
            total_sum += pref_sum[j]-pref_sum[i-1];
        }
    }
    println!("{}", total_sum);
}
