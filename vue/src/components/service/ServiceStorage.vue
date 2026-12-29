<script setup lang="ts">
import { computed } from 'vue';
import { StorageCard } from 'vuesp-components/storage';

import { createFsAdapter } from '@/composables/storage/fsAdapter';
import { useStorageBrowser } from '@/composables/storage/useStorageBrowser';
import { useLocale } from '@/composables/useLocale';
import { VUESP_STORAGE } from '@/generated/vuespConfig';

const { getLocale } = useLocale();

const showFs = VUESP_STORAGE.fs;
const fs = showFs ? useStorageBrowser(createFsAdapter()) : null;

const locale = computed(() => (getLocale() === 'en' ? 'en' : 'ru'));
</script>

<template>
  <div class="grid grid-cols-1 gap-4">
    <StorageCard v-if="fs" :browser="fs" :locale="locale" />
  </div>
</template>
