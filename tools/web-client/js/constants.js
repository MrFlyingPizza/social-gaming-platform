/**
 * constants.js
 * Centralized constants for the Social Gaming web client
 */

// CSS Class Names
export const CSS_CLASSES = {
    STATUS_MESSAGE: 'status-message',
    ERROR: 'error',
    SUCCESS: 'success',
    MESSAGE: 'message'
};

// Text Messages
export const MESSAGES = {
    // Connection messages
    CONNECTING: 'Connecting to server...',
    CONNECTION_FAILED: 'Connection Failed',
    CONNECTION_CLOSED: 'Connection closed',

    // Create game messages
    SELECT_FILE_FIRST: 'Please select a game file first',
    SELECT_GAME_FILE: 'Please select a .game file',
    UPLOADING_FILE: 'Uploading game file...',
    UPLOAD_FAILED: 'Failed to upload game file',
    GAME_CREATED: 'Game created successfully!',

    // Join game messages
    ENTER_GAME_ID: 'Please enter a game ID',
    JOINING_GAME: 'Joining game...',
    JOINED_GAME: 'Joined game successfully!',

    // Send messages
    SEND_FAILED: 'Failed to Send',

    // Server responses
    UNEXPECTED_MESSAGE: 'Unexpected Server Message'
};

// Display Styles
export const DISPLAY = {
    BLOCK: 'block',
    NONE: 'none'
};

// WebSocket States
export const WS_STATE = {
    OPEN: WebSocket.OPEN,
    CONNECTING: WebSocket.CONNECTING,
    CLOSING: WebSocket.CLOSING,
    CLOSED: WebSocket.CLOSED
};

// Close Codes
export const CLOSE_CODE = {
    NORMAL: 1000
};

// DOM Element IDs
export const ELEMENT_IDS = {
    SEND_BTN: 'sendBtn',
    CLOSE_BTN: 'closeBtn',
    MESSAGE_INPUT: 'messageInput',
    SEND_STATUS: 'sendStatus',
    MESSAGES_CONTAINER: 'messagesContainer',
    CONNECTION_CONTROLS: 'connectionControls',
    GAME_FILE_INPUT: 'gameFileInput',
    CREATE_GAME_BTN: 'createGameBtn',
    CREATE_GAME_STATUS: 'createGameStatus',
    FILE_INFO: 'fileInfo',
    GAME_ID_INPUT: 'gameIdInput',
    JOIN_GAME_BTN: 'joinGameBtn',
    JOIN_GAME_STATUS: 'joinGameStatus',
    CREATE_GAME_PANEL: 'createGamePanel',
    JOIN_GAME_PANEL: 'joinGamePanel'
};

// File validation
export const FILE = {
    EXTENSION: '.game',
    SIZE_UNIT: 1024
};

// Timing
export const TIMING = {
    CREATE_DELAY_MS: 100
};

// WebSocket Protocol
export const PROTOCOL = {
    CREATE_COMMAND: 'CREATE',
    JOIN_PREFIX: 'JOIN'
};
