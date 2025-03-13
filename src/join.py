from collections import defaultdict

def hash_function(value, num_partitions):
    return hash(value) % num_partitions

def partition_relation(relation, key_index, num_partitions):
    """Partitions a relation based on a hash function."""
    partitions = defaultdict(list)
    for row in relation:
        partition_key = hash_function(row[key_index], num_partitions)
        partitions[partition_key].append(row)
    return partitions

def hash_join(partition_r, partition_s, key_index_r, key_index_s):
    """Performs hash join on two partitions."""
    hash_table = defaultdict(list)
    for row in partition_r:
        hash_table[row[key_index_r]].append(row)
    
    result = []
    for row in partition_s:
        key = row[key_index_s]
        if key in hash_table:
            for matching_row in hash_table[key]:
                result.append(matching_row + row)
    
    return result

def partitioned_hash_join(R, S, key_index_r, key_index_s, num_partitions):
    """Performs a partitioned hash join between two relations R and S."""
    # Step 1: Partition both relations
    partitions_R = partition_relation(R, key_index_r, num_partitions)
    partitions_S = partition_relation(S, key_index_s, num_partitions)
    
    # Step 2: Perform hash join on each partition
    result = []
    for i in range(num_partitions):
        if i in partitions_R and i in partitions_S:
            result.extend(hash_join(partitions_R[i], partitions_S[i], key_index_r, key_index_s))
    
    return result

# Example usage
R = [(1, 'Alice'), (2, 'Bob'), (3, 'Charlie'), (4, 'David')]
S = [(1, 'Math'), (2, 'Science'), (3, 'History')]

num_partitions = 3
joined_result = partitioned_hash_join(R, S, 0, 0, num_partitions)
for row in joined_result:
    print(row)
